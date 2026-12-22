





#ifndef LAYOUT_PAINTING_WRPATHRECORDER_H_
#define LAYOUT_PAINTING_WRPATHRECORDER_H_

#include <limits>

#include "mozilla/Maybe.h"
#include "mozilla/gfx/2D.h"
#include "mozilla/webrender/WebRenderTypes.h"
#include "nsTArray.h"

namespace mozilla {
class CachedWrPath;
namespace wr {
class DisplayListBuilder;
}


class WrPathRecorder final : public gfx::PathBuilder {
 public:
  MOZ_DECLARE_REFCOUNTED_VIRTUAL_TYPENAME(WrPathRecorder, override)

  WrPathRecorder() : PathBuilder(gfx::FillRule::FILL_WINDING) {}

  void MoveTo(const gfx::Point& aPoint) override;
  void LineTo(const gfx::Point& aPoint) override;
  void BezierTo(const gfx::Point& aCP1, const gfx::Point& aCP2,
                const gfx::Point& aCP3) override;
  void QuadraticBezierTo(const gfx::Point& aCP1,
                         const gfx::Point& aCP2) override;
  void Close() override;
  void Arc(const gfx::Point& aOrigin, float aRadius, float aStartAngle,
           float aEndAngle, bool aAntiClockwise) override;

  
  already_AddRefed<gfx::Path> Finish() override;

  void Reset(gfx::FillRule aFillRule) override;

  void Transform(const gfx::Matrix& aTransform) override;

  gfx::BackendType GetBackendType() const override {
    return gfx::BackendType::NONE;
  }

  bool IsActive() const override { return !mCommands.IsEmpty(); }

  
  
  bool IsEmptyOrNonFinite() const { return mPoints.IsEmpty() || !mAllFinite; }

  
  
  
  
  wr::LayoutRect ClipRect(const gfx::Size& aAntialiasOutset) const {
    return InflatedClipRect(Bounds(), 0.0f, aAntialiasOutset);
  }

  
  
  static wr::LayoutRect InflatedClipRect(const wr::LayoutRect& aBounds,
                                         float aOutset,
                                         const gfx::Size& aAntialiasOutset);

  
  
  
  
  static gfx::Size AntialiasOutset(const gfx::Matrix& aToDevice);

  
  
  
  already_AddRefed<CachedWrPath> TakeCachedPath(
      const gfx::Matrix& aTransform, const gfx::Size& aAntialiasOutset);

 private:
  wr::LayoutRect Bounds() const {
    return wr::LayoutRect{wr::LayoutPoint{mMin.x, mMin.y},
                          wr::LayoutPoint{mMax.x, mMax.y}};
  }
  
  
  wr::LayoutRect MakeRelativeTo(const wr::LayoutRect& aRect);
  void BeginSubPath(const gfx::Point& aPoint);
  
  void EnsureSubPath();
  void EndSubPath();
  void PushPoint(const gfx::Point& aPoint);
  void AccumulateBounds(const gfx::Point& aPoint);
  void ResetBounds();

  static constexpr float kInfinity = std::numeric_limits<float>::infinity();

  nsTArray<wr::PathCommand> mCommands;
  nsTArray<wr::LayoutPoint> mPoints;
  gfx::Point mMin{kInfinity, kInfinity};
  gfx::Point mMax{-kInfinity, -kInfinity};
  bool mAllFinite = true;
  bool mInSubPath = false;
};

}  

#endif  
