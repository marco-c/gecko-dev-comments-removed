




#include "WindowSurfaceX11.h"

#include "gfxPlatform.h"

namespace mozilla::widget {

WindowSurfaceX11::WindowSurfaceX11(Display* aDisplay, Window aWindow,
                                   Visual* aVisual, unsigned int aDepth)
    : mDisplay(aDisplay),
      mWindow(aWindow),
      mVisual(aVisual),
      mDepth(aDepth),
      mFormat(GetVisualFormat(aVisual, aDepth)) {}

static bool Is101010(const Visual* aVisual) {
  return aVisual->red_mask == 0x3ff00000 && aVisual->green_mask == 0xffc00 &&
         aVisual->blue_mask == 0x3ff;
}


gfx::SurfaceFormat WindowSurfaceX11::GetVisualFormat(const Visual* aVisual,
                                                     unsigned int aDepth) {
  switch (aDepth) {
    case 32:
      if (Is101010(aVisual)) {
        return gfx::SurfaceFormat::R10G10B10A2_UINT32;
      }
      [[fallthrough]];
    case 24: {
      const bool alpha = aDepth == 32;
      if (aVisual->green_mask != 0xff00) {
        break;
      }
      if (aVisual->red_mask == 0xff0000 && aVisual->blue_mask == 0xff) {
        return alpha ? gfx::SurfaceFormat::B8G8R8A8
                     : gfx::SurfaceFormat::B8G8R8X8;
      }
      if (aVisual->red_mask == 0xff && aVisual->blue_mask == 0xff0000) {
        return alpha ? gfx::SurfaceFormat::R8G8B8A8
                     : gfx::SurfaceFormat::R8G8B8X8;
      }
      break;
    }
    case 30:
      if (Is101010(aVisual)) {
        return gfx::SurfaceFormat::R10G10B10X2_UINT32;
      }
      break;
    case 16:
      if (aVisual->red_mask == 0xf800 && aVisual->green_mask == 0x07e0 &&
          aVisual->blue_mask == 0x1f) {
        return gfx::SurfaceFormat::R5G6B5_UINT16;
      }
      break;
  }

  return gfx::SurfaceFormat::UNKNOWN;
}

}  
