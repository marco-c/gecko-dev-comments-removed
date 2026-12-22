






#ifndef skgpu_graphite_MtlBackendContext_DEFINED
#define skgpu_graphite_MtlBackendContext_DEFINED

#include "include/gpu/graphite/Context.h"
#include "include/ports/SkCFObject.h"
#include "include/private/SkAPI.h"

#import <CoreFoundation/CoreFoundation.h>
#include <memory>

class SkContext;
struct SkContextOptions;

namespace skgpu::graphite {




struct SK_API MtlBackendContext {
    sk_cfp<CFTypeRef> fDevice;
    sk_cfp<CFTypeRef> fQueue;
};

namespace ContextFactory {
SK_API std::unique_ptr<Context> MakeMetal(const MtlBackendContext&, const ContextOptions&);
} 

} 

namespace SkContexts {


std::unique_ptr<SkContext> MakeGraphite(const skgpu::graphite::MtlBackendContext& mtlContext,
                                        const SkContextOptions& contextOptions,
                                        const skgpu::graphite::ContextOptions& graphiteOptions);

}  

#endif 
