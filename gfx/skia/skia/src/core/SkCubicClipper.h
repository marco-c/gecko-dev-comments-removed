







#ifndef SkCubicClipper_DEFINED
#define SkCubicClipper_DEFINED

#include "include/core/SkRect.h"
#include "include/core/SkScalar.h"
#include "include/core/SkSpan.h"
#include "include/core/SkTypes.h"

struct SkPoint;







class SkCubicClipper {
public:
    SkCubicClipper();

    void setClip(const SkIRect& clip);

    [[nodiscard]] bool clipCubic(SkSpan<const SkPoint, 4> src, SkSpan<SkPoint, 4> dst);

    [[nodiscard]] static bool ChopMonoAtY(SkSpan<const SkPoint, 4> pts, SkScalar y, SkScalar* t);
private:
    SkRect      fClip;
};

#endif  
