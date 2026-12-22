






#include "src/core/SkMask.h"

#include "include/private/SkMalloc.h"
#include "include/private/SkMath.h"
#include "include/private/SkTFitsIn.h"
#include "include/private/SkTo.h"
#include "src/core/SkSafeMath.h"

#include <array>




static int32_t safeMul32(int32_t a, int32_t b) {
    int64_t size = sk_64_mul(a, b);
    if (size > 0 && SkTFitsIn<int32_t>(size)) {
        return size;
    }
    return 0;
}

size_t SkMask::computeImageSize() const {
    return safeMul32(fBounds.height(), fRowBytes);
}

size_t SkMask::computeTotalImageSize() const {
    size_t size = this->computeImageSize();
    if (fFormat == SkMask::k3D_Format) {
        size = safeMul32(SkToS32(size), 3);
    }
    return size;
}




uint8_t* SkMaskBuilder::AllocImage(size_t size, AllocType at) {
    size_t aligned_size = SkSafeMath::Align4(size);
    unsigned flags = SK_MALLOC_THROW;
    if (at == kZeroInit_Alloc) {
        flags |= SK_MALLOC_ZERO_INITIALIZE;
    }
    return static_cast<uint8_t*>(sk_malloc_flags(aligned_size, flags));
}




void SkMaskBuilder::FreeImage(void* image) {
    sk_free(image);
}

SkMaskBuilder SkMaskBuilder::PrepareDestination(int radiusX, int radiusY, const SkMask& src) {
    const SkIRect& s = src.fBounds;
    SkASSERT(radiusX >= 0);
    SkASSERT(radiusY >= 0);

    SkSafeMath safe;

    SkMaskBuilder dst;
    dst.image() = nullptr;
    dst.format() = SkMask::kA8_Format;

    
    
    int left = safe.subInt(s.fLeft, radiusX);
    int top = safe.subInt(s.fTop, radiusY);
    int right = safe.addInt(s.fRight, radiusX);
    int bottom = safe.addInt(s.fBottom, radiusY);
    int dstW = safe.subInt(right, left);
    int dstH = safe.subInt(bottom, top);
    int toAlloc = safe.mulInt(dstW, dstH);

    
    
    
    if (!safe || radiusX < 0 || radiusY < 0 || s.isEmpty()) {
        dst.bounds().setEmpty();
        dst.rowBytes() = 0;
        return dst;
    }

    dst.bounds().setLTRB(left, top, right, bottom);
    dst.rowBytes() = SkTo<uint32_t>(dstW);

    if (src.fImage != nullptr) {
        dst.image() = SkMaskBuilder::AllocImage(toAlloc);
    }

    return dst;
}




static constexpr auto gMaskFormatToShift = std::to_array<int>({
    ~0, 
    0,  
    0,  
    2,  
    1,  
    0,  
});

static int maskFormatToShift(SkMask::Format format) {
    SkASSERT((unsigned)format < std::size(gMaskFormatToShift));
    SkASSERT(SkMask::kBW_Format != format);
    return gMaskFormatToShift[format];
}

const void* SkMask::getAddr(int x, int y) const {
    SkASSERT(kBW_Format != fFormat);
    SkASSERT(fBounds.contains(x, y));
    SkASSERT(fImage);

    const char* addr = (const char*)fImage;
    addr += (y - fBounds.fTop) * fRowBytes;
    addr += (x - fBounds.fLeft) << maskFormatToShift(fFormat);
    return addr;
}
