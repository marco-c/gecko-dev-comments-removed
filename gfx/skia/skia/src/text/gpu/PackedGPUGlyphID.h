






#ifndef sktext_gpu_PackedGPUGlyphID_DEFINED
#define sktext_gpu_PackedGPUGlyphID_DEFINED

#include "src/core/SkGlyph.h"
#include "src/gpu/MaskFormat.h"

namespace sktext::gpu {






struct PackedGPUGlyphID {
    
    
    constexpr PackedGPUGlyphID(SkPackedGlyphID id,
                               skgpu::MaskFormat format,
                               int padding,
                               bool isSDF)
            : fID(id.value() | PackGPUData(format, padding, isSDF)) {}

    bool operator==(const PackedGPUGlyphID& that) const { return fID == that.fID; }
    bool operator!=(const PackedGPUGlyphID& that) const { return !(*this == that); }

    explicit constexpr operator SkPackedGlyphID() const { return this->packedGlyphID(); }

    
    constexpr SkPackedGlyphID packedGlyphID() const { return SkPackedGlyphID(fID); }

    constexpr skgpu::MaskFormat maskFormat() const {
        return static_cast<skgpu::MaskFormat>((fID >> kMaskFormatOffset) & kMaskFormatMask);
    }

    constexpr int padding() const {
        return static_cast<int>((fID >> kPaddingOffset) & kPaddingMask);
    }

    constexpr bool isSDF() const {
        return SkToBool((fID >> kSDFOffset) & kSDFMask);
    }

    
    
    uint32_t hash() const {
        return SkChecksum::CheapMix(fID);
    }

private:
    
    
    enum {
        
        kMaskFormatBits = 2u,
        kPaddingBits = 2u, 
        kSDFBits = 1u,

        
        kMaskFormatOffset = SkPackedGlyphID::kEndData,
        kPaddingOffset = kMaskFormatOffset + kMaskFormatBits,
        kSDFOffset = kPaddingOffset + kPaddingBits,
        kEndGPUData = kSDFOffset + kSDFBits,

        
        kMaskFormatMask = (1u << kMaskFormatBits) - 1,
        kPaddingMask = (1u << kPaddingBits) - 1,
        kSDFMask = (1u << kSDFBits) - 1,
    };

    static_assert(skgpu::kMaskFormatCount <= (1 << kMaskFormatBits));
    static_assert(kEndGPUData <= 32); 

    static constexpr uint32_t PackGPUData(skgpu::MaskFormat format, int padding, bool isSDF) {
        SkASSERT((uint32_t) format < (1u << kMaskFormatBits));
        SkASSERT(0 <= padding && padding < (1 << kPaddingBits));
        return ((uint32_t) format << kMaskFormatOffset) |
               ((uint32_t) padding << kPaddingOffset) |
               ((uint32_t) isSDF << kSDFOffset);
    }

    uint32_t fID;
};

} 

#endif  
