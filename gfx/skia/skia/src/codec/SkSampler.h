





#ifndef SkSampler_DEFINED
#define SkSampler_DEFINED

#include "include/codec/SkCodec.h"
#include "include/core/SkColorType.h"
#include "include/core/SkTypes.h"
#include "include/private/SkNoncopyable.h"
#include "src/codec/SkCodecPriv.h"

#include <cstddef>
#include <cstdint>

struct SkImageInfo;

class SkSampler : public SkNoncopyable {
public:
    
    static constexpr uint32_t kBGR_101010x_XR_Zero = (384u << 0) | (384u << 10) | (384u << 20);
    static constexpr uint64_t kBGRA_10101010_XR_Zero =
            (uint64_t{384} << (0 + 6)) | (uint64_t{384} << (16 + 6)) | (uint64_t{384} << (32 + 6)) |
            (uint64_t{384} << (48 + 6));

    



    int setSampleX(int sampleX) {
        return this->onSetSampleX(sampleX);
    }

    


    void setSampleY(int sampleY) {
        fSampleY = sampleY;
    }

    


    int sampleY() const {
        return fSampleY;
    }

    




    bool rowNeeded(int row) const {
        return (row - SkCodecPriv::GetStartCoord(fSampleY)) % fSampleY == 0;
    }

    





















    static void Fill(const SkImageInfo& info, void* dst, size_t rowBytes,
                     SkCodec::ZeroInitialized zeroInit);

    static bool FillIsZeroBytes(SkColorType colorType) {
        return colorType != kBGR_101010x_XR_SkColorType &&
               colorType != kBGRA_10101010_XR_SkColorType;
    }

    virtual int fillWidth() const = 0;

    SkSampler()
        : fSampleY(1)
    {}

    virtual ~SkSampler() {}
private:
    int fSampleY;

    virtual int onSetSampleX(int) = 0;
};

#endif 
