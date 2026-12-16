





#include "mozilla/CachedWrPath.h"

#include <cmath>

#include "mozilla/AppUnits.h"
#include "mozilla/webrender/WebRenderAPI.h"

namespace mozilla {



static gfx::Point GridTranslation(const gfx::Matrix& aTransform) {
  const float auPerPx = float(AppUnitsPerCSSPixel());
  return gfx::Point(std::round(aTransform._31 * auPerPx) / auPerPx,
                    std::round(aTransform._32 * auPerPx) / auPerPx);
}


static gfx::Point OffGridTranslation(const gfx::Matrix& aTransform) {
  return aTransform.GetTranslation() - GridTranslation(aTransform);
}

CachedWrPath::~CachedWrPath() {
  if (mPath) {
    wr_path_delete(mPath);
  }
}

bool CachedWrPath::Matches(const gfx::Matrix& aTransform) const {
  return aTransform._11 == mTransform._11 && aTransform._12 == mTransform._12 &&
         aTransform._21 == mTransform._21 && aTransform._22 == mTransform._22 &&
         OffGridTranslation(aTransform) == OffGridTranslation(mTransform);
}

wr::LayoutVector2D CachedWrPath::TranslationTo(
    const gfx::Matrix& aTransform) const {
  const gfx::Point delta =
      GridTranslation(aTransform) - GridTranslation(mTransform);
  return wr::LayoutVector2D{delta.x, delta.y};
}

wr::LayoutRect CachedWrPath::ClipRect(const gfx::Matrix& aTransform) const {
  const wr::LayoutVector2D delta = TranslationTo(aTransform);
  return wr::LayoutRect{
      wr::LayoutPoint{mClipRect.min.x + delta.x, mClipRect.min.y + delta.y},
      wr::LayoutPoint{mClipRect.max.x + delta.x, mClipRect.max.y + delta.y}};
}

wr::WrClipId CachedWrPath::DefineClip(wr::DisplayListBuilder& aBuilder,
                                      wr::FillRule aFillRule,
                                      const gfx::Matrix& aTransform) const {
  MOZ_ASSERT(Matches(aTransform));
  if (!mPath || !Matches(aTransform)) {
    return aBuilder.DefineRectClip(Nothing(), wr::LayoutRect{});
  }
  return aBuilder.DefineSharedPathClip(*mPath, ClipRect(aTransform), aFillRule);
}

}  
