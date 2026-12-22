






#ifndef SkContext_DEFINED
#define SkContext_DEFINED

#include "include/core/SkRecorder.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <cstddef>
#include <memory>

class SkCapture;
class SkCaptureManager;
class SkContextPriv;
class SkContextPrivConst;
class SkGPUContext;
class SkOpenTypeSVGDecoder;
class SkSharedState;
class SkTraceMemoryDump;
struct SkContextOptions;

namespace skgpu::graphite {
struct RecorderOptions;
}






class SK_API SkContext final {
public:
    SkContext(const SkContext&) = delete;
    SkContext(SkContext&&) = delete;
    SkContext& operator=(const SkContext&) = delete;
    SkContext& operator=(SkContext&&) = delete;

    ~SkContext();

    SkContextPriv priv();
    SkContextPrivConst priv() const;

    


    void startCapture();

    


    sk_sp<SkCapture> endCapture();

    enum class BackendSelection {
        
        kAutomatic,
        
        kCPU,
        
        kGPU,
    };

    


    std::unique_ptr<SkRecorder> makeRecorder(
            BackendSelection backend,
            const skgpu::graphite::RecorderOptions* graphiteOptions = nullptr);

    size_t fontCacheLimit() const;
    size_t setFontCacheLimit(size_t bytes);
    size_t fontCacheUsed() const;

    int fontCacheCountLimit() const;
    int setFontCacheCountLimit(int count);
    int fontCacheCountUsed() const;

    void purgeFontCache();
    void purgePinnedFontCache();

    size_t resourceCacheTotalBytesUsed() const;
    size_t resourceCacheTotalByteLimit() const;
    size_t setResourceCacheTotalByteLimit(size_t newLimit);

    size_t resourceCacheSingleAllocationByteLimit() const;
    size_t setResourceCacheSingleAllocationByteLimit(size_t newLimit);

    void purgeResourceCache();

    int typefaceCacheCountLimit() const;
    int setTypefaceCacheCountLimit(int count);

    void dumpMemoryStatistics(SkTraceMemoryDump* dump);

private:
    explicit SkContext(const SkContextOptions&);
    SkContext(const SkContextOptions&, std::unique_ptr<SkGPUContext> gpuContext);

    friend class SkContextPrivConst;
    friend class SkContextPriv;
    friend class SkContextCtorAccessor;

    sk_sp<SkCaptureManager> fCaptureManager;
    sk_sp<SkSharedState> fSharedState;

    std::unique_ptr<SkGPUContext> fGPUContext;
};

#endif  
