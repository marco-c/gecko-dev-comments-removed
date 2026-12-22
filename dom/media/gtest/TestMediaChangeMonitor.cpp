



#include "AOMDecoder.h"
#include "MediaData.h"
#include "MediaInfo.h"
#include "MockDecoderModule.h"
#include "PDMFactory.h"
#include "gtest/gtest.h"
#include "mozilla/gtest/WaitFor.h"

using namespace mozilla;

namespace {


class RecordingDecoder final : public MockVideoDataDecoder {
 public:
  RecordingDecoder(const CreateDecoderParams& aParams,
                   nsTArray<gfx::IntSize>* aSampleSizes)
      : MockVideoDataDecoder(aParams), mSampleSizes(aSampleSizes) {}

  RefPtr<DecodePromise> Decode(MediaRawData* aSample) override {
    const VideoInfo* info =
        aSample->mTrackInfo ? aSample->mTrackInfo->GetAsVideoInfo() : nullptr;
    mSampleSizes->AppendElement(info ? info->mImage : gfx::IntSize());
    return DecodePromise::CreateAndResolve(DecodedData(), __func__);
  }

 private:
  ~RecordingDecoder() override = default;

  nsTArray<gfx::IntSize>* const mSampleSizes;
};

already_AddRefed<MediaRawData> CreateAV1KeyframeSample(
    const gfx::IntSize& aImageSize) {
  AOMDecoder::AV1SequenceInfo seqInfo;
  seqInfo.mImage = aImageSize;
  seqInfo.mOperatingPoints.AppendElement(AOMDecoder::OperatingPoint());
  nsresult rv;
  
  RefPtr<MediaByteBuffer> seqHdr =
      AOMDecoder::CreateSequenceHeader(seqInfo, rv);
  if (NS_FAILED(rv) || !seqHdr) {
    return nullptr;
  }
  RefPtr<MediaRawData> sample =
      new MediaRawData(seqHdr->Elements(), seqHdr->Length());
  sample->mKeyframe = true;
  return sample.forget();
}

}  




TEST(MediaChangeMonitor, AV1SamplesCarrySizeFromFirstSequenceHeader)
{
  constexpr gfx::IntSize kPlaceholderSize{320, 180};
  constexpr gfx::IntSize kStreamSize{2560, 1600};

  RefPtr<MockDecoderModule> pdm = new MockDecoderModule();
  nsTArray<gfx::IntSize> sampleSizes;
  EXPECT_CALL(*pdm, CreateVideoDecoder)
      .WillRepeatedly([&](const CreateDecoderParams& aParams) {
        RefPtr<MediaDataDecoder> decoder =
            new RecordingDecoder(aParams, &sampleSizes);
        return decoder.forget();
      });
  PDMFactory::AutoForcePDM autoForcePDM(pdm);
  RefPtr<PDMFactory> factory = MakeRefPtr<PDMFactory>();

  VideoInfo info(kPlaceholderSize);
  info.mMimeType = "video/av1"_ns;
  auto created = WaitFor(factory->CreateDecoder(CreateDecoderParams{info}));
  ASSERT_TRUE(created.isOk());
  RefPtr<MediaDataDecoder> decoder = created.unwrap();
  ASSERT_TRUE(WaitFor(decoder->Init()).isOk());

  RefPtr<MediaRawData> sample = CreateAV1KeyframeSample(kStreamSize);
  ASSERT_TRUE(sample);
  auto decoded = WaitFor(decoder->Decode(sample));
  ASSERT_TRUE(decoded.isOk())
  << decoded.unwrapErr().Description().get();

  ASSERT_EQ(sampleSizes.Length(), 1u);
  EXPECT_EQ(sampleSizes[0].width, kStreamSize.width);
  EXPECT_EQ(sampleSizes[0].height, kStreamSize.height);

  WaitForResolve(decoder->Shutdown());
}
