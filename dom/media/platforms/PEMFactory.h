



#if !defined(PEMFactory_h_)
#  define PEMFactory_h_

#  include "MediaCodecsSupport.h"
#  include "PlatformEncoderModule.h"

namespace mozilla {

class StaticMutex;
enum class RemoteMediaIn;

using PEMCreateEncoderPromise = PlatformEncoderModule::CreateEncoderPromise;
using PEMSupportsEncoderPromise = PlatformEncoderModule::SupportsEncoderPromise;

class PEMFactory final {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(PEMFactory)

  PEMFactory();

  
  
  
  
  already_AddRefed<MediaDataEncoder> CreateEncoder(
      const EncoderConfig& aConfig, const RefPtr<TaskQueue>& aTaskQueue);

  RefPtr<PlatformEncoderModule::CreateEncoderPromise> CreateEncoderAsync(
      const EncoderConfig& aConfig, const RefPtr<TaskQueue>& aTaskQueue);

  media::EncodeSupportSet Supports(const EncoderConfig& aConfig) const;
  media::EncodeSupportSet SupportsCodec(CodecType aCodec) const;

  
  
  Maybe<uint32_t> MaxPixelsPerFrame(CodecType aCodec) const;

  
  
  
  
  RefPtr<PEMSupportsEncoderPromise> SupportsAsync(
      const EncoderConfig& aConfig) const;

  static media::MediaCodecsSupported Supported(bool aForceRefresh = false);
  static media::EncodeSupportSet SupportsCodec(
      CodecType aCodec, const media::MediaCodecsSupported& aSupported,
      RemoteMediaIn aLocation);

#  ifdef ENABLE_TESTS
  
  class MOZ_RAII AutoForcePEM {
   public:
    explicit AutoForcePEM(PlatformEncoderModule* aPEM) { ForcePEM(aPEM); }
    ~AutoForcePEM() { ForcePEM(nullptr); }
    AutoForcePEM(const AutoForcePEM&) = delete;
    AutoForcePEM(AutoForcePEM&&) = delete;
    AutoForcePEM& operator=(const AutoForcePEM&) = delete;
    AutoForcePEM& operator=(AutoForcePEM&&) = delete;
  };
#  endif

 private:
  void InitGpuPEMs();
  void InitRddPEMs();
  void InitUtilityPEMs();
  void InitContentPEMs();
  void InitDefaultPEMs();

  RefPtr<PlatformEncoderModule::CreateEncoderPromise>
  CheckAndMaybeCreateEncoder(const EncoderConfig& aConfig, uint32_t aIndex,
                             const RefPtr<TaskQueue>& aTaskQueue);

  RefPtr<PlatformEncoderModule::CreateEncoderPromise> CreateEncoderWithPEM(
      PlatformEncoderModule* aPEM, const EncoderConfig& aConfig,
      const RefPtr<TaskQueue>& aTaskQueue);
  virtual ~PEMFactory() = default;
  
  already_AddRefed<PlatformEncoderModule> FindPEM(
      const EncoderConfig& aConfig) const;

  nsTArray<RefPtr<PlatformEncoderModule>> mCurrentPEMs;

  static StaticMutex sSupportedMutex;

#  ifdef ENABLE_TESTS
  static void ForcePEM(PlatformEncoderModule* aPEM);
#  endif
};

}  

#endif 
