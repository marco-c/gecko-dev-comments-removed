



#ifndef SHMBufSurface_h_
#define SHMBufSurface_h_

#include "Units.h"
#ifdef MOZ_WAYLAND
#  include "WUniquePtr.h"
#endif
#include "mozilla/RefPtr.h"
#include "mozilla/gfx/2D.h"
#include "mozilla/gfx/Types.h"
#include "mozilla/ipc/SharedMemoryHandle.h"
#include "mozilla/ipc/SharedMemoryMapping.h"
#include "mozilla/layers/LayersSurfaces.h"
#include "mozilla/widget/BufferSurface.h"

struct wl_shm_pool;
namespace mozilla::layers {
class BufferDescriptor;
class SurfaceDescriptorSHMSurface;
}  
class DMABufSurface;

class SHMBufSurface : public BufferSurface {
 public:
  SHMBufSurface* GetAsSHMBufSurface() override { return this; }
  static RefPtr<SHMBufSurface> Create(
      uint8_t* aBuffer, const mozilla::layers::BufferDescriptor& aDescriptor);

  void* GetImageData() override;
  virtual uint8_t* MapPlane(uint8_t aPlane, int32_t& aStride,
                            mozilla::gfx::IntSize& aSize) {
    return nullptr;
  }

  virtual already_AddRefed<DMABufSurface> UploadToDMABufSurface(
      mozilla::gl::GLContext* aGLContext) {
    return nullptr;
  }

  mozilla::ipc::MutableSharedMemoryHandle CloneShmHandle() const {
    return mShmHandle.Clone();
  }

  
  
  
  bool Serialize(mozilla::layers::SurfaceDescriptorSHMSurface& aOutDescriptor);

  SHMBufSurface();

 protected:
  ~SHMBufSurface() override;

  
  
  bool CreateTexture(mozilla::gl::GLContext* aGLContext, int aPlane) override;

  
  
  
  
  virtual bool UploadTexture(int aPlane, bool aNeedInit) = 0;

  
  uint8_t* mBuffer = nullptr;

#ifdef MOZ_WAYLAND
  
  
  
  mozilla::WUniquePtr<wl_shm_pool> mShmPool;
#endif
  mozilla::ipc::MutableSharedMemoryHandle mShmHandle;
  mozilla::ipc::SharedMemoryMapping mShm;
};

class SHMBufSurfaceRGBA final : public SHMBufSurface {
 public:
  static RefPtr<SHMBufSurfaceRGBA> Create(const mozilla::gfx::IntSize& aSize,
                                          int32_t aFOURCCFormat);
  static RefPtr<SHMBufSurfaceRGBA> Create(
      uint8_t* aBuffer, const mozilla::layers::BufferDescriptor& aDescriptor);
  static RefPtr<SHMBufSurfaceRGBA> Create(
      mozilla::layers::SurfaceDescriptorSHMSurface&& aDesc);

  already_AddRefed<mozilla::gfx::DataSourceSurface> GetAsSourceSurface()
      override;
  already_AddRefed<mozilla::gfx::DrawTarget> Lock() override;

  uint8_t* MapPlane(uint8_t aPlane, int32_t& aStride,
                    mozilla::gfx::IntSize& aSize) override;

  already_AddRefed<DMABufSurface> UploadToDMABufSurface(
      mozilla::gl::GLContext* aGLContext) override;

  int GetTextureCount() override { return 1; }

#ifdef MOZ_WAYLAND
  wl_buffer* CreateWlBuffer() override;
#endif

  SHMBufSurfaceRGBA();

 private:
  ~SHMBufSurfaceRGBA() override = default;

  bool UploadTexture(int aPlane, bool aNeedInit) override;

  bool CreateImpl(const mozilla::gfx::IntSize& aSize, int32_t aFOURCCFormat);
  bool CreateImpl(uint8_t* aBuffer,
                  const mozilla::layers::BufferDescriptor& aDescriptor);
  bool CreateImpl(mozilla::ipc::MutableSharedMemoryHandle&& aHandle,
                  const mozilla::layers::RGBDescriptor& aDescriptor);
};

class SHMBufSurfaceYUV final : public SHMBufSurface {
 public:
  static RefPtr<SHMBufSurfaceYUV> Create(
      uint8_t* aBuffer, const mozilla::layers::BufferDescriptor& aDescriptor);

  already_AddRefed<mozilla::gfx::DataSourceSurface> GetAsSourceSurface()
      override {
    return nullptr;
  };

  uint8_t* MapPlane(uint8_t aPlane, int32_t& aStride,
                    mozilla::gfx::IntSize& aSize) override;

  already_AddRefed<DMABufSurface> UploadToDMABufSurface(
      mozilla::gl::GLContext* aGLContext) override;

  SHMBufSurfaceYUV();

 private:
  ~SHMBufSurfaceYUV() override = default;

  bool UploadTexture(int aPlane, bool aNeedInit) override;

  bool CreateImpl(uint8_t* aBuffer,
                  const mozilla::layers::BufferDescriptor& aDescriptor);
};

#endif
