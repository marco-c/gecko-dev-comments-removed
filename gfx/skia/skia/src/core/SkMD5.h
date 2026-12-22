






#ifndef SkMD5_DEFINED
#define SkMD5_DEFINED

#include "include/core/SkSpan.h"
#include "include/core/SkStream.h"
#include "include/core/SkString.h"
#include "include/private/SkTo.h"

#include <array>
#include <cstdint>
#include <cstring>


class SkMD5 : public SkWStream {
public:
    SkMD5();

    

    bool write(SkSpan<const uint8_t> input);

    




    bool write(const void* buffer, size_t size) final;

    size_t bytesWritten() const final { return SkToSizeT(this->byteCount); }

    struct Digest {
        SkString toHexString() const;
        SkString toLowercaseHexString() const;
        bool operator==(Digest const& other) const {
            return data == other.data;
        }
        bool operator!=(Digest const& other) const {
            return !(*this == other);
        }

        std::array<uint8_t, 16> data;
    };

    
    Digest finish();

private:
    uint64_t byteCount;  
    std::array<uint32_t, 4> state;   
    std::array<uint8_t, 64> buffer;  
};

#endif
