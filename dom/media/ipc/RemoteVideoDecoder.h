


#ifndef include_dom_media_ipc_RemoteVideoDecoderChild_h
#define include_dom_media_ipc_RemoteVideoDecoderChild_h
#include <map>

#include "RemoteDecoderChild.h"
#include "RemoteDecoderParent.h"
#include "RemoteMediaManagerChild.h"
#include "mozilla/layers/VideoBridgeChild.h"

namespace mozilla::layers {
class BufferRecycleBin;
}  

namespace mozilla {

class KnowsCompositorVideo : public layers::KnowsCompositor {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(KnowsCompositorVideo, override)

  RefPtr<layers::TextureForwarder> GetTextureForwarder() override;
  layers::LayersIPCActor* GetLayersIPCActor() override;

  static already_AddRefed<KnowsCompositorVideo> TryCreateForIdentifier(
      const layers::TextureFactoryIdentifier& aIdentifier);

 private:
  KnowsCompositorVideo() = default;
  virtual ~KnowsCompositorVideo() = default;
};

using mozilla::ipc::IPCResult;

class RemoteVideoDecoderChild : public RemoteDecoderChild {
 public:
  explicit RemoteVideoDecoderChild(RemoteMediaIn aLocation);

  MOZ_IS_CLASS_INIT MediaResult
  InitIPDL(const VideoInfo& aVideoInfo, float aFramerate,
           const CreateDecoderParams::OptionSet& aOptions,
           const Maybe<uint64_t>& aMediaEngineId,
           const Maybe<TrackingId>& aTrackingId, PRemoteCDMActor* aCDM);

  MediaResult ProcessOutput(DecodedOutputIPDL&& aDecodedData) override;

 protected:
  void OnDecode(const nsTArray<RefPtr<MediaRawData>>& aSamples) override;
  void OnFlush() override;

 private:
  RefPtr<mozilla::layers::BufferRecycleBin> mBufferRecycleBin;
  
  
  
  
  std::map<int64_t, gfx::IntSize> mDisplaySizes MOZ_GUARDED_BY(mManagerThread);
};

class RemoteVideoDecoderParent final : public RemoteDecoderParent {
 public:
  RemoteVideoDecoderParent(RemoteMediaManagerParent* aParent,
                           const VideoInfo& aVideoInfo, float aFramerate,
                           const CreateDecoderParams::OptionSet& aOptions,
                           nsISerialEventTarget* aManagerThread,
                           TaskQueue* aDecodeTaskQueue,
                           const Maybe<uint64_t>& aMediaEngineId,
                           Maybe<TrackingId> aTrackingId,
                           RemoteCDMParent* aCDM);

  using TextureFactoryIdentifierPromise =
      MozPromise<Maybe<layers::TextureFactoryIdentifier>, nsresult,
                  true>;
  
  
  
  
  static RefPtr<TextureFactoryIdentifierPromise> GetTextureFactoryIdentifier();

 protected:
  void ActorDestroy(ActorDestroyReason aWhy) override;

  IPCResult RecvConstruct(ConstructResolver&& aResolver) override;

  MediaResult ProcessDecodedData(MediaDataDecoder::DecodedData&& aData,
                                 DecodedOutputIPDL& aDecodedData) override;

  MediaResult AdjustDecodeError(const MediaResult& aError) override;

 private:
  void CreateDecoder(const Maybe<layers::TextureFactoryIdentifier>& aIdentifier,
                     ConstructResolver&& aResolver);

  
  
  
  
  
  const VideoInfo mVideoInfo;
  const float mFramerate;
  RefPtr<KnowsCompositorVideo> mKnowsCompositor;
  MozPromiseRequestHolder<TextureFactoryIdentifierPromise> mIdentifierRequest;
};

}  

#endif  
