

#ifndef SkPDFGraphicStackState_DEFINED
#define SkPDFGraphicStackState_DEFINED

#include <array>
#include "include/core/SkColor.h"
#include "include/core/SkMatrix.h"
#include "include/core/SkScalar.h"
#include "include/private/SkFloatingPoint.h"
#include "src/core/SkClipStack.h"
#include "src/partition_alloc/raw_ptr.h"

#include <cstdint>

class SkDynamicMemoryWStream;
struct SkIRect;



struct SkPDFGraphicStackState {
    struct Entry {
        SkMatrix fMatrix = SkMatrix::I();
        uint32_t fClipStackGenID = SkClipStack::kWideOpenGenID;
        SkColor4f fColor = {SK_FloatNaN, SK_FloatNaN, SK_FloatNaN, SK_FloatNaN};
        SkScalar fTextScaleX = 1;  
        int fShaderIndex = -1;
        int fGraphicStateIndex = -1;
    };
    
    inline static constexpr int kMaxStackDepth = 2;
    std::array<Entry, kMaxStackDepth + 1> fEntries;
    int fStackDepth = 0;
    raw_ptr<SkDynamicMemoryWStream> fContentStream;

    SkPDFGraphicStackState(SkDynamicMemoryWStream* s = nullptr) : fContentStream(s) {}
    void updateClip(const SkClipStack* clipStack, const SkIRect& bounds);
    void updateMatrix(const SkMatrix& matrix);
    void updateDrawingState(const Entry& state);
    void push();
    void pop();
    void drainStack();
    Entry* currentEntry() { return &fEntries[fStackDepth]; }
};

#endif  
