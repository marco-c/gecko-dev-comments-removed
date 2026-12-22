






#ifndef GrGLMakeEpoxyEGLInterface_DEFINED
#define GrGLMakeEpoxyEGLInterface_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"

struct GrGLInterface;

namespace GrGLInterfaces {
SK_API sk_sp<const GrGLInterface> MakeEpoxyEGL();
}

#endif  
