





#ifndef SkPathWriter_DEFINED
#define SkPathWriter_DEFINED

#include "include/core/SkPath.h"
#include "include/core/SkPathBuilder.h"
#include "include/core/SkPoint.h"
#include "include/core/SkScalar.h"
#include "include/private/SkOnlyStackAllocatable.h"
#include "include/private/SkTArray.h"

class SkOpPtT;





class SkPathWriter {
public:
    SK_ONLY_STACK_ALLOCATABLE;

    SkPathWriter(SkPathFillType);
    void assemble();
    void conicTo(const SkPoint& pt1, const SkOpPtT* pt2, SkScalar weight);
    void cubicTo(const SkPoint& pt1, const SkPoint& pt2, const SkOpPtT* pt3);
    bool deferredLine(const SkOpPtT* pt);
    void deferredMove(const SkOpPtT* pt);
    void finishContour();
    bool hasMove() const { return !fFirstPtT; }
    void init();
    bool isClosed() const;
    SkPath nativePath() { return fBuilder.detach(); }
    void quadTo(const SkPoint& pt1, const SkOpPtT* pt2);

private:
    bool changedSlopes(const SkOpPtT* pt) const;
    void close();
    void lineTo();
    bool matchedLast(const SkOpPtT*) const;
    void moveTo();
    bool someAssemblyRequired();
    SkPoint update(const SkOpPtT* pt);

    SkPathBuilder fBuilder;
    SkPathBuilder fCurrent;  
    skia_private::TArray<SkPathBuilder> fPartials;   
    skia_private::TArray<const SkOpPtT*> fEndPtTs;  
    const SkOpPtT* fDefer[2];  
    const SkOpPtT* fFirstPtT;  
};

#endif 
