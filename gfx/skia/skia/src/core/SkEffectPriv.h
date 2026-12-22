






#ifndef SkEffectPriv_DEFINED
#define SkEffectPriv_DEFINED

#include "include/core/SkColor.h"
#include "include/core/SkColorType.h"
#include "include/core/SkRect.h"
#include "include/private/SkOnlyStackAllocatable.h"

class SkArenaAlloc;
class SkColorSpace;
class SkRasterPipeline;
class SkSurfaceProps;


struct SkStageRec {
    SK_ONLY_STACK_ALLOCATABLE;

    SkRasterPipeline*       fPipeline;
    SkArenaAlloc*           fAlloc;
    SkColorType             fDstColorType;
    SkColorSpace*           fDstCS;         
    SkColor4f               fPaintColor;
    const SkSurfaceProps&   fSurfaceProps;
    
    
    
    SkRect fDstBounds;
};

#endif 
