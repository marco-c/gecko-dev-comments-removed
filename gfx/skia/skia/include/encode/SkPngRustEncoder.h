





#ifndef SkPngRustEncoder_DEFINED
#define SkPngRustEncoder_DEFINED

#include <cstdint>
#include <memory>

#include "include/core/SkDataTable.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

class GrDirectContext;
class SkData;
class SkEncoder;
class SkImage;
class SkPixmap;
class SkWStream;

struct SkGainmapInfo;

namespace skhdr {
class Metadata;
}

namespace SkPngRustEncoder {




enum class CompressionLevel : uint8_t {
    
    kLow,

    
    kMedium,

    
    kHigh,
};









struct Options {
    CompressionLevel fCompressionLevel = CompressionLevel::kMedium;

    













    sk_sp<SkDataTable> fComments;

    


    const skhdr::Metadata* fHdrMetadata = nullptr;

    









    const SkPixmap* fGainmap = nullptr;
    const SkGainmapInfo* fGainmapInfo = nullptr;
};








SK_API bool Encode(SkWStream* dst, const SkPixmap& src, const Options& options);




SK_API sk_sp<SkData> Encode(const SkPixmap& src, const Options& options);









SK_API sk_sp<SkData> Encode(GrDirectContext* ctx, const SkImage* img, const Options& options);











SK_API std::unique_ptr<SkEncoder> Make(SkWStream* dst, const SkPixmap& src, const Options& options);

}  

#endif  
