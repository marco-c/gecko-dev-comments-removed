






#ifndef SkGPUContext_DEFINED
#define SkGPUContext_DEFINED

#include "include/private/SkAPI.h"

#include <chrono>
#include <cstddef>
#include <memory>
#include <optional>

class SkRecorder;
class SkTraceMemoryDump;

namespace skgpu::graphite {
struct RecorderOptions;
}








class SK_API SkGPUContext {
public:
    SkGPUContext(const SkGPUContext&) = delete;
    SkGPUContext(SkGPUContext&&) = delete;
    SkGPUContext& operator=(const SkGPUContext&) = delete;
    SkGPUContext& operator=(SkGPUContext&&) = delete;

    virtual ~SkGPUContext() = default;

    



    virtual bool submit() = 0;

    


    virtual void checkAsyncWorkCompletion() = 0;

    



    virtual void freeGpuResources() = 0;

    





    virtual void performDeferredCleanup(
            std::chrono::milliseconds msNotUsed,
            std::optional<std::chrono::microseconds> microsMaxPurgingDur = std::nullopt) = 0;

    


    virtual size_t currentBudgetedBytes() const = 0;

    


    virtual size_t currentPurgeableBytes() const = 0;

    


    virtual size_t maxBudgetedBytes() const = 0;

    



    virtual void setMaxBudgetedBytes(size_t bytes) = 0;

    



    virtual void dumpMemoryStatistics(SkTraceMemoryDump* traceMemoryDump) const = 0;

    


    virtual bool isDeviceLost() const = 0;

    


    virtual int maxTextureSize() const = 0;

    


    virtual bool supportsProtectedContent() const = 0;

    


    virtual std::unique_ptr<SkRecorder> makeRecorder(
            const skgpu::graphite::RecorderOptions* graphiteOptions) = 0;

protected:
    SkGPUContext() = default;
};

#endif  
