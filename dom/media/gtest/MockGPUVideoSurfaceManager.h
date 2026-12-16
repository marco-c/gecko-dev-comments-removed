




#ifndef DOM_MEDIA_GTEST_MOCKGPUVIDEOSURFACEMANAGER_H_
#define DOM_MEDIA_GTEST_MOCKGPUVIDEOSURFACEMANAGER_H_

#include <utility>

#include "GPUVideoImage.h"
#include "mozilla/layers/LayersSurfaces.h"

namespace mozilla::layers {

class MockGPUVideoSurfaceManager : public IGPUVideoSurfaceManager {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(MockGPUVideoSurfaceManager, override)

  
  explicit MockGPUVideoSurfaceManager(
      RefPtr<Image> aReadbackYCbCrImage = nullptr)
      : mReadbackYCbCrImage(std::move(aReadbackYCbCrImage)) {}

  already_AddRefed<gfx::SourceSurface> Readback(
      const SurfaceDescriptorGPUVideo&) override {
    return nullptr;
  }
  already_AddRefed<Image> ReadbackYCbCr(
      const SurfaceDescriptorGPUVideo&) override {
    ++mReadbackYCbCrCount;
    return do_AddRef(mReadbackYCbCrImage);
  }
  already_AddRefed<Image> TransferToImage(const SurfaceDescriptorGPUVideo&,
                                          const gfx::IntSize&,
                                          const gfx::ColorDepth&,
                                          const Maybe<gfx::ChromaSubsampling>&,
                                          gfx::YUVColorSpace, gfx::ColorSpace2,
                                          gfx::TransferFunction,
                                          gfx::ColorRange) override {
    return nullptr;
  }
  void DeallocateSurfaceDescriptor(const SurfaceDescriptorGPUVideo&) override {}
  void OnSetCurrent(const SurfaceDescriptorGPUVideo&) override {}

  uint32_t ReadbackYCbCrCount() const { return mReadbackYCbCrCount; }

 protected:
  virtual ~MockGPUVideoSurfaceManager() = default;

 private:
  const RefPtr<Image> mReadbackYCbCrImage;
  uint32_t mReadbackYCbCrCount = 0;
};

}  

#endif  
