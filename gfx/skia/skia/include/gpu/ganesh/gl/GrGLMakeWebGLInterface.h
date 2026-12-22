





#ifndef GrGLMakeWebGLInterface_DEFINED
#define GrGLMakeWebGLInterface_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

struct GrGLInterface;

namespace GrGLInterfaces {
SK_API sk_sp<const GrGLInterface> MakeWebGL();
}

#endif  
