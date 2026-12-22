






#ifndef GrD3DDirectContext_DEFINED
#define GrD3DDirectContext_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <memory>

class GrDirectContext;
class SkContext;
struct GrContextOptions;
struct GrD3DBackendContext;
struct SkContextOptions;

namespace GrDirectContexts {




SK_API sk_sp<GrDirectContext> MakeD3D(const GrD3DBackendContext& backendContext,
                                      const GrContextOptions& options);
SK_API sk_sp<GrDirectContext> MakeD3D(const GrD3DBackendContext& backendContext);
}  

namespace SkContexts {


std::unique_ptr<SkContext> MakeGanesh(const GrD3DBackendContext& backendContext,
                                      const SkContextOptions& contextOptions,
                                      const GrContextOptions& grOptions);

}  

#endif
