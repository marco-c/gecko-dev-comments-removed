






#ifndef SkContextPriv_DEFINED
#define SkContextPriv_DEFINED

#include "include/core/SkContext.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkGPUContext.h"
#include "include/private/SkOnlyStackAllocatable.h"
#include "src/core/SkSharedState.h"

#include <memory>

class SkContext;




class SkContextPrivConst {
public:
    SK_ONLY_STACK_ALLOCATABLE;

    const SkSharedState* sharedState() const { return fConstContext->fSharedState.get(); }

protected:
    explicit SkContextPrivConst(const SkContext* context) : fConstContext(context) {}

private:
    
    const SkContextPrivConst* operator&() const = delete;
    SkContextPrivConst& operator=(const SkContextPrivConst&) = delete;

    friend class SkContext;

    const SkContext* fConstContext;
};




class SkContextPriv : public SkContextPrivConst {
public:
    SkSharedState* sharedState() { return fContext->fSharedState.get(); }

private:
    friend class SkContext;

    explicit SkContextPriv(SkContext* context) : SkContextPrivConst(context), fContext(context) {}

    
    SkContextPriv* operator&() = delete;
    SkContextPriv& operator=(const SkContextPriv&) = delete;

    SkContext* fContext;
};





class SkContextCtorAccessor {
public:
    
    static std::unique_ptr<SkContext> MakeContext(const SkContextOptions& options);

    
    static std::unique_ptr<SkContext> MakeContext(const SkContextOptions& options,
                                                  std::unique_ptr<SkGPUContext> gpuContext);
};

namespace SkContexts {





SkContext* GetGlobalSkContext(bool enableRuntimeOpts = false);
}

#endif  
