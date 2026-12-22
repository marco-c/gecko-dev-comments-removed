






#ifndef GrMtlDirectContext_DEFINED
#define GrMtlDirectContext_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <memory>

class GrDirectContext;
class SkContext;
struct GrContextOptions;
struct GrMtlBackendContext;
struct SkContextOptions;

namespace GrDirectContexts {







SK_API sk_sp<GrDirectContext> MakeMetal(const GrMtlBackendContext&, const GrContextOptions&);
SK_API sk_sp<GrDirectContext> MakeMetal(const GrMtlBackendContext&);
}  

namespace SkContexts {


std::unique_ptr<SkContext> MakeGanesh(const GrMtlBackendContext& mtlContext,
                                      const SkContextOptions& contextOptions,
                                      const GrContextOptions& grOptions);

}  

#endif
