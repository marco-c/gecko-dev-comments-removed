






#ifndef SkSerialProcs_DEFINED
#define SkSerialProcs_DEFINED

#include "include/core/SkFourByteTag.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <cstddef>
#include <optional>

class SkData;
class SkImage;
class SkPicture;
class SkReadBuffer;
class SkStream;
class SkTypeface;
enum SkAlphaType : int;
namespace sktext::gpu {
    class Slug;
}

using SkSerialReturnType = sk_sp<const SkData>;









using SkSerialPictureProc = SkSerialReturnType (*)(SkPicture*, void* ctx);
using SkSerialImageProc = SkSerialReturnType (*)(SkImage*, void* ctx);
using SkSerialTypefaceProc = SkSerialReturnType (*)(SkTypeface*, void* ctx);





using SkDeserialPictureProc = sk_sp<SkPicture> (*)(const void* data, size_t length, void* ctx);














using SkDeserialImageProc = sk_sp<SkImage> (*)(const void* data,
                                               size_t length,
                                               std::optional<SkAlphaType>,
                                               void* ctx);

using SkDeserialImageFromDataProc = sk_sp<SkImage> (*)(sk_sp<SkData>,
                                                       std::optional<SkAlphaType>,
                                                       void* ctx);






using SkSlugProc = sk_sp<sktext::gpu::Slug> (*)(SkReadBuffer&, void* ctx);






using SkDeserialTypefaceStreamProc = sk_sp<SkTypeface> (*)(SkStream&, void* ctx);
using SkDeserialTypefaceProc = sk_sp<SkTypeface> (*)(const void* data, size_t length, void* ctx);

using SkDeserialAllowTagsProc = bool(*)(SkFourByteTag, void* ctx);

struct SK_API SkSerialProcs {
    SkSerialPictureProc fPictureProc = nullptr;
    void*               fPictureCtx = nullptr;

    SkSerialImageProc   fImageProc = nullptr;
    void*               fImageCtx = nullptr;

    SkSerialTypefaceProc fTypefaceProc = nullptr;
    void*                fTypefaceCtx = nullptr;
};

struct SK_API SkDeserialProcs {
    SkDeserialPictureProc        fPictureProc = nullptr;
    void*                        fPictureCtx = nullptr;

    SkDeserialImageProc          fImageProc = nullptr;
    SkDeserialImageFromDataProc  fImageDataProc = nullptr;
    void*                        fImageCtx = nullptr;

    SkSlugProc                   fSlugProc = nullptr;
    void*                        fSlugCtx = nullptr;

    SkDeserialTypefaceStreamProc fTypefaceStreamProc = nullptr;
    void*                        fTypefaceCtx = nullptr;

    
    
    
    bool                         fAllowSkSL = true;

    
    SkDeserialAllowTagsProc      fAllowTagsProc = nullptr;
    void*                        fAllowTagsCtx = nullptr;
};

#endif
