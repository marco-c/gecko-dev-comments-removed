





#include "mozilla/gfx/DisplayPrimaries.h"

#include <cmath>

#include "Colorspaces.h"

namespace mozilla::gfx {

static bool IsPlausibleChromaticity(const qcms_CIE_xyY& aPoint) {
  constexpr double kEdgeTolerance = 1e-5;
  return aPoint.x > 0 && aPoint.y > 0 &&
         aPoint.x + aPoint.y <= 1 + kEdgeTolerance;
}

static bool IsInsideTriangle(const qcms_CIE_xyYTRIPLE& aPrimaries,
                             const qcms_CIE_xyY& aPoint) {
  auto side = [&](const qcms_CIE_xyY& a, const qcms_CIE_xyY& b) {
    return (b.x - a.x) * (aPoint.y - a.y) - (b.y - a.y) * (aPoint.x - a.x);
  };
  double d1 = side(aPrimaries.red, aPrimaries.green);
  double d2 = side(aPrimaries.green, aPrimaries.blue);
  double d3 = side(aPrimaries.blue, aPrimaries.red);
  return (d1 > 0 && d2 > 0 && d3 > 0) || (d1 < 0 && d2 < 0 && d3 < 0);
}

bool AreDisplayPrimariesPlausible(const DisplayPrimaries& aPrimaries) {
  const qcms_CIE_xyYTRIPLE& rgb = aPrimaries.mRGB;
  return IsPlausibleChromaticity(rgb.red) &&
         IsPlausibleChromaticity(rgb.green) &&
         IsPlausibleChromaticity(rgb.blue) &&
         IsPlausibleChromaticity(aPrimaries.mWhite) &&
         IsInsideTriangle(rgb, aPrimaries.mWhite);
}

bool DisplayExtendsBeyondSRGB(const qcms_CIE_xyYTRIPLE& aPrimaries) {
  
  
  constexpr float kTolerance = 0.02f;
  const color::Chromaticities display{.rx = float(aPrimaries.red.x),
                                      .ry = float(aPrimaries.red.y),
                                      .gx = float(aPrimaries.green.x),
                                      .gy = float(aPrimaries.green.y),
                                      .bx = float(aPrimaries.blue.x),
                                      .by = float(aPrimaries.blue.y)};
  const auto toSRGB = color::ColorspaceTransform::Create(
      {display, std::nullopt, std::nullopt},
      {color::Chromaticities::Rec709(), std::nullopt, std::nullopt});
  for (const auto& primary : {color::vec3({1, 0, 0}), color::vec3({0, 1, 0}),
                              color::vec3({0, 0, 1})}) {
    const auto rgb = toSRGB.DstFromSrc(primary);
    for (float c : {rgb.x(), rgb.y(), rgb.z()}) {
      
      if (!std::isfinite(c)) {
        return false;
      }
      if (c < -kTolerance || c > 1 + kTolerance) {
        return true;
      }
    }
  }
  return false;
}

}  
