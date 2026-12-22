





#ifndef SkBezierCurves_DEFINED
#define SkBezierCurves_DEFINED

#include "include/core/SkSpan.h"

#include <array>

struct SkPoint;












class SkBezierCubic {
public:

    








    static std::array<double, 2> EvalAt(const double curve[8], double t);

    










    static void Subdivide(SkSpan<const double, 8> curve, double t, SkSpan<double, 14> twoCurves);

    








    static std::array<double, 4> ConvertToPolynomial(const double curve[8], bool yValues);

    static SkSpan<const float> IntersectWithHorizontalLine(
            SkSpan<const SkPoint> controlPoints, float yIntercept,
            float intersectionStorage[3]);

    static SkSpan<const float> Intersect(
            double AX, double BX, double CX, double DX,
            double AY, double BY, double CY, double DY,
            float toIntersect, float intersectionsStorage[3]);
};

class SkBezierQuad {
public:
    static SkSpan<const float> IntersectWithHorizontalLine(
            SkSpan<const SkPoint> controlPoints, float yIntercept,
            float intersectionStorage[2]);

    












    static SkSpan<const float> Intersect(
            double AX, double BX, double CX,
            double AY, double BY, double CY,
            double yIntercept,
            float intersectionStorage[2]);
};

#endif  
