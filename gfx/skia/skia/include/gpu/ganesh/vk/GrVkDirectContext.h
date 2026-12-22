






#ifndef GrVkDirectContext_DEFINED
#define GrVkDirectContext_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <memory>

class GrDirectContext;
class SkContext;
struct GrContextOptions;
struct SkContextOptions;
namespace skgpu {
struct VulkanBackendContext;
}

namespace GrDirectContexts {







SK_API sk_sp<GrDirectContext> MakeVulkan(const skgpu::VulkanBackendContext&,
                                         const GrContextOptions&);
SK_API sk_sp<GrDirectContext> MakeVulkan(const skgpu::VulkanBackendContext&);
}

namespace SkContexts {


std::unique_ptr<SkContext> MakeGanesh(const skgpu::VulkanBackendContext& vkContext,
                                      const SkContextOptions& contextOptions,
                                      const GrContextOptions& grOptions);

}  


#endif
