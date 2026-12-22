






#ifndef GrGLDirectContext_DEFINED
#define GrGLDirectContext_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

#include <memory>

class GrDirectContext;
class SkContext;
struct GrContextOptions;
struct GrGLInterface;
struct SkContextOptions;

namespace GrDirectContexts {



SK_API sk_sp<GrDirectContext> MakeGL(sk_sp<const GrGLInterface>, const GrContextOptions&);
SK_API sk_sp<GrDirectContext> MakeGL(sk_sp<const GrGLInterface>);
#if !defined(SK_DISABLE_LEGACY_GL_MAKE_NATIVE_INTERFACE)
SK_API sk_sp<GrDirectContext> MakeGL(const GrContextOptions&);
SK_API sk_sp<GrDirectContext> MakeGL();
#endif
}

namespace SkContexts {


std::unique_ptr<SkContext> MakeGanesh(sk_sp<const GrGLInterface> glInterface,
                                      const SkContextOptions& contextOptions,
                                      const GrContextOptions& grOptions);

}  

#endif
