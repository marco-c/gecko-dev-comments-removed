






#ifndef SkWebpEncoder_DEFINED
#define SkWebpEncoder_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/core/SkSpan.h" 
#include "include/encode/SkEncoder.h"
#include "include/private/SkAPI.h"

class GrDirectContext;
class SkData;
class SkImage;
class SkPixmap;
class SkWStream;
struct skcms_ICCProfile;

namespace skhdr {
class Metadata;
}

namespace SkWebpEncoder {

enum class Compression {
    kLossy,
    kLossless,
};

struct SK_API Options {
    











    Compression fCompression = Compression::kLossy;
    float fQuality = 100.0f;

    


    const skhdr::Metadata* fHdrMetadata = nullptr;

    




    int fMethod = -1;
};







SK_API bool Encode(SkWStream* dst, const SkPixmap& src, const Options& options);




SK_API sk_sp<SkData> Encode(const SkPixmap& src, const Options& options);









SK_API sk_sp<SkData> Encode(GrDirectContext* ctx, const SkImage* img, const Options& options);













SK_API bool EncodeAnimated(SkWStream* dst,
                           SkSpan<const SkEncoder::Frame> src,
                           const Options& options);
} 

#endif
