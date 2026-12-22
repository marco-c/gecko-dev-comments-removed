






#ifndef SkJpegEncoder_DEFINED
#define SkJpegEncoder_DEFINED

#include "include/codec/SkEncodedOrigin.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <memory>
#include <optional>

class GrDirectContext;
class SkColorSpace;
class SkData;
class SkEncoder;
class SkImage;
class SkPixmap;
class SkWStream;
class SkYUVAPixmaps;
struct skcms_ICCProfile;

namespace skhdr {
class Metadata;
}

namespace SkJpegEncoder {

enum class AlphaOption {
    kIgnore,
    kBlendOnBlack,
};

enum class Downsample {
    


    k420,

    


    k422,

    


    k444,
};

struct Options {
    


    int fQuality = 100;

    






    Downsample fDownsample = Downsample::k420;

    







    AlphaOption fAlphaOption = AlphaOption::kIgnore;

    


    const SkData* xmpMetadata = nullptr;

    


    const skhdr::Metadata* fHdrMetadata = nullptr;

    std::optional<SkEncodedOrigin> fOrigin;
};







SK_API bool Encode(SkWStream* dst, const SkPixmap& src, const Options& options);
SK_API bool Encode(SkWStream* dst,
                   const SkYUVAPixmaps& src,
                   const SkColorSpace* srcColorSpace,
                   const Options& options);




SK_API sk_sp<SkData> Encode(const SkPixmap& src, const Options& options);









SK_API sk_sp<SkData> Encode(GrDirectContext* ctx, const SkImage* img, const Options& options);









SK_API std::unique_ptr<SkEncoder> Make(SkWStream* dst, const SkPixmap& src, const Options& options);
SK_API std::unique_ptr<SkEncoder> Make(SkWStream* dst,
                                       const SkYUVAPixmaps& src,
                                       const SkColorSpace* srcColorSpace,
                                       const Options& options);
}  

#endif
