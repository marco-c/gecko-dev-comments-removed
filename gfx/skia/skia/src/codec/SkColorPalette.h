






#ifndef SkColorPalette_DEFINED
#define SkColorPalette_DEFINED

#include "include/core/SkColor.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkTypes.h"
#include "include/private/SkTemplates.h"








class SkColorPalette : public SkRefCnt {
public:
    

    SkColorPalette(const SkPMColor colors[], int count);
    ~SkColorPalette() override;

    

    int count() const { return fCount; }

    


    SkPMColor operator[](int index) const {
        SkASSERT(fColors != nullptr && (unsigned)index < (unsigned)fCount);
        return fColors[index];
    }

    
    const SkPMColor* readColors() const { return fColors.get(); }

private:
    skia_private::AutoTMalloc<SkPMColor> fColors;
    int                                  fCount;

    using INHERITED = SkRefCnt;
};

#endif
