






#include "include/core/RasterContext.h"

#include "include/core/SkContext.h"
#include "include/core/SkContextOptions.h"
#include "src/core/SkContextPriv.h"

namespace SkContexts {


std::unique_ptr<SkContext> MakeRaster(const SkContextOptions& options) {
    return SkContextCtorAccessor::MakeContext(options);
}

}  
