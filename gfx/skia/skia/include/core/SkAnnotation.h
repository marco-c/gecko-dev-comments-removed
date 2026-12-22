






#ifndef SkAnnotation_DEFINED
#define SkAnnotation_DEFINED

#include "include/core/SkTypes.h"

class SkCanvas;
class SkData;
struct SkPoint;
struct SkRect;












SK_API void SkAnnotateRectWithURL(SkCanvas*, const SkRect&, SkData*);









SK_API void SkAnnotateNamedDestination(SkCanvas*, const SkPoint&, SkData*);










SK_API void SkAnnotateLinkToDestination(SkCanvas*, const SkRect&, SkData*);

#endif
