






#ifndef RasterContext_DEFINED
#define RasterContext_DEFINED

#include "include/core/SkRefCnt.h"

#include <memory>

class SkContext;
struct SkContextOptions;

namespace SkContexts {


std::unique_ptr<SkContext> MakeRaster(const SkContextOptions& options);

}  

#endif  
