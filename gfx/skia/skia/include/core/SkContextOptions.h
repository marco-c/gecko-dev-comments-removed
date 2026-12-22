






#ifndef SkContextOptions_DEFINED
#define SkContextOptions_DEFINED

#include "include/core/SkExecutor.h"
#include "include/core/SkGraphics.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkTypes.h"
#include "include/private/SkAPI.h"
#include "include/utils/SkEventTracer.h"
#include "include/utils/SkLogHandler.h"

#include <cstddef>

#ifndef SK_DEFAULT_IMAGE_CACHE_LIMIT
    #define SK_DEFAULT_IMAGE_CACHE_LIMIT (32 * 1024 * 1024)
#endif

#ifndef SK_DEFAULT_FONT_CACHE_COUNT_LIMIT
    #define SK_DEFAULT_FONT_CACHE_COUNT_LIMIT 2048
#endif

#ifndef SK_DEFAULT_FONT_CACHE_LIMIT
    #define SK_DEFAULT_FONT_CACHE_LIMIT (2 * 1024 * 1024)
#endif

struct SK_API SkContextOptions {
    SkContextOptions() = default;

    



    int fTypefaceCacheCountLimit = 1024;

    




    size_t fResourceCacheTotalByteLimit = SK_DEFAULT_IMAGE_CACHE_LIMIT;

    







    size_t fResourceCacheSingleAllocationByteLimit = 0;

    



    int fFontCacheCountLimit = SK_DEFAULT_FONT_CACHE_COUNT_LIMIT;

    



    size_t fFontCacheLimit = SK_DEFAULT_FONT_CACHE_LIMIT;

    






    bool fThreadSafeSharedResources = true;

    




    std::unique_ptr<SkFunctionalExecutor> fExecutor;

    


    std::unique_ptr<SkLogHandler> fLogHandler;

    



    std::unique_ptr<SkEventTracer> fEventTracer;

    


    SkGraphics::OpenTypeSVGDecoderFactory fSVGDecoderFactory;

    


    SkGraphics::ImageGeneratorFromEncodedDataFactory fImageGeneratorFactory;

    



    bool fEnableCapture = false;

    



    bool fEnableRuntimeOpts = true;
};

#endif  
