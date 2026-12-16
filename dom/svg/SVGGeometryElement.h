



#ifndef DOM_SVG_SVGGEOMETRYELEMENT_H_
#define DOM_SVG_SVGGEOMETRYELEMENT_H_

#include "Units.h"
#include "mozilla/EnumeratedArray.h"
#include "mozilla/dom/SVGAnimatedNumber.h"
#include "mozilla/dom/SVGGraphicsElement.h"
#include "mozilla/gfx/2D.h"

namespace mozilla {

class SVGMarkerFrame;
class CachedWrPath;

struct SVGMark {
  enum class Type {
    Start,
    Mid,
    End,
  };

  gfx::Point pos;
  float angle;
  Type type;
  SVGMark(const gfx::Point& aPos, float aAngle, Type aType)
      : pos(aPos), angle(aAngle), type(aType) {}
};


template <>
struct MaxContiguousEnumValue<SVGMark::Type> {
  static constexpr auto value = SVGMark::Type::End;
};

using SVGMarkerFrames = EnumeratedArray<SVGMark::Type, SVGMarkerFrame*>;

namespace dom {

class DOMSVGAnimatedNumber;
class DOMSVGPoint;

using SVGGeometryElementBase = mozilla::dom::SVGGraphicsElement;

class SVGGeometryElement : public SVGGeometryElementBase {
 protected:
  using CapStyle = mozilla::gfx::CapStyle;
  using DrawTarget = mozilla::gfx::DrawTarget;
  using FillRule = mozilla::gfx::FillRule;
  using Float = mozilla::gfx::Float;
  using Matrix = mozilla::gfx::Matrix;
  using Path = mozilla::gfx::Path;
  using Point = mozilla::gfx::Point;
  using PathBuilder = mozilla::gfx::PathBuilder;
  using Rect = mozilla::gfx::Rect;
  using StrokeOptions = mozilla::gfx::StrokeOptions;

 public:
  explicit SVGGeometryElement(
      already_AddRefed<mozilla::dom::NodeInfo> aNodeInfo);

  NS_IMPL_FROMNODE_HELPER(SVGGeometryElement, IsSVGGeometryElement())

  void AfterSetAttr(int32_t aNamespaceID, nsAtom* aName,
                    const nsAttrValue* aValue, const nsAttrValue* aOldValue,
                    nsIPrincipal* aSubjectPrincipal, bool aNotify) override;
  bool IsSVGGeometryElement() const override { return true; }

  



  void ClearAnyCachedPath() final;

  





  CachedWrPath* GetCachedWrPath() const;
  void SetCachedWrPath(CachedWrPath* aPath) const;

  virtual bool AttributeDefinesGeometry(const nsAtom* aName);

  








  bool GeometryDependsOnCoordCtx();

  virtual bool IsMarkable();
  virtual void GetMarkPoints(nsTArray<SVGMark>* aMarks);

  
















  virtual Maybe<Rect> GetGeometryBounds(
      const StrokeOptions& aStrokeOptions, const Matrix& aToBoundsSpace,
      const Matrix* aToNonScalingStrokeSpace = nullptr) {
    return Nothing();
  }

  





  class SimpleShape {
   public:
    bool IsRoundedRect() const { return mType == Type::RoundedRect; }
    bool IsLine() const { return mType == Type::Line; }
    
    bool IsRect() const {
      return mType == Type::RoundedRect && mRadii == CSSSize();
    }

    void SetRoundedRect(const CSSRect& aRect, const CSSSize& aRadii) {
      mRect = aRect;
      mRadii = aRadii;
      mType = Type::RoundedRect;
    }
    void SetEllipse(const CSSPoint& aCenter, const CSSSize& aRadii) {
      SetRoundedRect(
          CSSRect(aCenter - CSSPoint(aRadii.width, aRadii.height), aRadii * 2),
          aRadii);
    }
    void SetLine(const CSSPoint& aStart, const CSSPoint& aEnd) {
      mRect = CSSRect(aStart.x, aStart.y, aEnd.x, aEnd.y);
      mType = Type::Line;
    }
    void Reset() { mType = Type::None; }

    const CSSRect& AsRect() const {
      MOZ_ASSERT(IsRoundedRect());
      return mRect;
    }
    const CSSSize& Radii() const {
      MOZ_ASSERT(IsRoundedRect());
      return mRadii;
    }
    CSSPoint Point1() const {
      MOZ_ASSERT(IsLine());
      return mRect.TopLeft();
    }
    CSSPoint Point2() const {
      MOZ_ASSERT(IsLine());
      return CSSPoint(mRect.width, mRect.height);
    }

   private:
    enum class Type { None, RoundedRect, Line };
    
    
    CSSRect mRect;
    CSSSize mRadii;
    Type mType = Type::None;
  };

  





  virtual void GetAsSimpleShape(SimpleShape* aShape) { aShape->Reset(); }

  




  virtual already_AddRefed<Path> GetOrBuildPath(const DrawTarget* aDrawTarget,
                                                FillRule fillRule);

  




  virtual already_AddRefed<Path> BuildPath(PathBuilder* aBuilder) = 0;

  






  Maybe<Rect> GetBounds(const Matrix& aPathTransform);

  








  Maybe<Rect> GetStrokedBounds(const StrokeOptions& aStrokeOptions,
                               const Matrix& aPathTransform,
                               const Matrix& aPathToBounds);

  



  virtual bool GetDistancesFromOriginToEndsOfVisibleSegments(
      FallibleTArray<double>* aOutput) {
    aOutput->Clear();
    double distances[] = {0.0, GetTotalLength()};
    return aOutput->AppendElements(Span<double>(distances), fallible);
  }

  














  virtual already_AddRefed<Path> GetOrBuildPathForMeasuring();

  











  virtual bool IsClosedLoop() const { return false; }

  



  bool IsGeometryChangedViaCSS(ComputedStyle const& aNewStyle,
                               ComputedStyle const& aOldStyle) const;

  



  FillRule GetFillRule();

  enum class PathLengthScaleUsageType { TextPath, Stroking };

  





  float GetPathLengthScale(PathLengthScaleUsageType aFor);

  
  already_AddRefed<DOMSVGAnimatedNumber> PathLength();
  MOZ_CAN_RUN_SCRIPT bool IsPointInFill(const DOMPointInit& aPoint);
  MOZ_CAN_RUN_SCRIPT bool IsPointInStroke(const DOMPointInit& aPoint);
  MOZ_CAN_RUN_SCRIPT float GetTotalLengthForBinding();
  MOZ_CAN_RUN_SCRIPT already_AddRefed<DOMSVGPoint> GetPointAtLength(
      float distance, ErrorResult& rv);

  gfx::Matrix LocalTransform() const;

 protected:
  ~SVGGeometryElement();

  
  NumberAttributesInfo GetNumberInfo() override;

  MOZ_CAN_RUN_SCRIPT void FlushIfNeeded();

  float GetTotalLength();

  static NumberInfo sNumberInfo;
  SVGAnimatedNumber mPathLength;
  mutable RefPtr<Path> mCachedPath;
  mutable RefPtr<CachedWrPath> mCachedWrPath;
  
  mutable AutoTArray<float, 4> mCachedWrPathLengths;

 private:
  already_AddRefed<Path> GetOrBuildPathForHitTest();

  
  
  
  
  AutoTArray<float, 4> ContextDependentLengths() const;

  already_AddRefed<Path> GetTransformedPath(const Matrix& aPathTransform);
};

}  
}  

#endif  
