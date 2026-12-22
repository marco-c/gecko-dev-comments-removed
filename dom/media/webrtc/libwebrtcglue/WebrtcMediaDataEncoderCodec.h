



#ifndef WebrtcMediaDataEncoderCodec_h_
#define WebrtcMediaDataEncoderCodec_h_

#include "MediaCodecsSupport.h"
#include "MediaConduitInterface.h"
#include "MediaInfo.h"
#include "MediaResult.h"
#include "PlatformEncoderModule.h"
#include "WebrtcGmpVideoCodec.h"
#include "common_video/include/bitrate_adjuster.h"
#include "modules/video_coding/include/video_codec_interface.h"
#include "mozilla/Atomics.h"

namespace mozilla {

class MediaData;
class PEMFactory;
class SharedThreadPool;
class TaskQueue;

class WebrtcMediaDataEncoder : public RefCountedWebrtcVideoEncoder {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(WebrtcMediaDataEncoder, final);

  static media::EncodeSupportSet SupportsCodec(
      const webrtc::VideoCodecType aCodecType);

  WebrtcMediaDataEncoder(const webrtc::SdpVideoFormat& aFormat,
                         HardwarePreference aHardwarePreference);

  int32_t InitEncode(const webrtc::VideoCodec* aCodecSettings,
                     const webrtc::VideoEncoder::Settings& aSettings) override;

  int32_t RegisterEncodeCompleteCallback(
      webrtc::EncodedImageCallback* aCallback) override;

  int32_t Shutdown() override;

  int32_t Encode(
      const webrtc::VideoFrame& aInputFrame,
      const std::vector<webrtc::VideoFrameType>* aFrameTypes) override;

  int32_t SetRates(
      const webrtc::VideoEncoder::RateControlParameters& aParameters) override;

  WebrtcVideoEncoder::EncoderInfo GetEncoderInfo() const override;
  MediaEventSource<uint64_t>* InitPluginEvent() override { return nullptr; }

  MediaEventSource<uint64_t>* ReleasePluginEvent() override { return nullptr; }

 private:
  virtual ~WebrtcMediaDataEncoder();

  bool SetupConfig(const webrtc::VideoCodec* aCodecSettings);
  already_AddRefed<MediaDataEncoder> CreateEncoder(
      const webrtc::VideoCodec* aCodecSettings);
  bool InitEncoder();

  const RefPtr<TaskQueue> mTaskQueue;
  const RefPtr<PEMFactory> mFactory;
  const Maybe<uint32_t> mMaxPixelsPerFrame;
  const HardwarePreference mHardwarePreference;
  RefPtr<MediaDataEncoder> mEncoder;
  
  
  
  Atomic<bool> mIsHardwareAccelerated{false};

  Mutex mCallbackMutex;
  webrtc::EncodedImageCallback* mCallback MOZ_GUARDED_BY(mCallbackMutex) =
      nullptr;
  MediaResult mError MOZ_GUARDED_BY(mCallbackMutex) = NS_OK;

  
  
  
  struct PendingFrame {
    media::TimeUnit mTime;
    uint32_t mRtpTimestamp = 0;
  };
  
  
  
  static constexpr size_t kMaxFramesInFlight = 15;
  Mutex mPendingMutex;
  
  
  
  AutoTArray<PendingFrame, kMaxFramesInFlight> mPendingFrames
      MOZ_GUARDED_BY(mPendingMutex);

  VideoInfo mInfo;
  webrtc::CodecParameterMap mFormatParams;
  webrtc::CodecSpecificInfo mCodecSpecific;
  webrtc::BitrateAdjuster mBitrateAdjuster;
  uint32_t mMaxFrameRate = {0};
  uint32_t mMinBitrateBps = {0};
  uint32_t mMaxBitrateBps = {0};
};

}  

#endif  
