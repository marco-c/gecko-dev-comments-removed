






#ifndef skgpu_graphite_PrecompileContext_DEFINED
#define skgpu_graphite_PrecompileContext_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SingleOwner.h"
#include "include/private/SkAPI.h"

#include <chrono>
#include <memory>
#include <string>

class SkData;

namespace skgpu::graphite {

class PrecompileContextPriv;
class ResourceProvider;
class SharedContext;









class SK_API PrecompileContext {
public:
    ~PrecompileContext();

    





    void purgePipelinesNotUsedInMs(std::chrono::milliseconds msNotUsed);

    enum class StatOptions {
        
        
        
        
        
        kPrecompile,
        
        
        kPipelineCache,
    };

    


    void reportPipelineStats(StatOptions option = StatOptions::kPrecompile);

    






    bool precompile(sk_sp<SkData> serializedPipelineKey);

    









    std::string getPipelineLabel(sk_sp<SkData> serializedPipelineKey,
                                 uint32_t* uniqueHash = nullptr);

    enum class ExternalFormatResult {
        kInvalid,               
        kNoExternalFormat,
        kHasExternalFormat
    };

    





    ExternalFormatResult containsExternalFormat(sk_sp<SkData> serializedPipelineKey) const;

    
    PrecompileContextPriv priv();
    const PrecompileContextPriv priv() const;  

private:
    friend class PrecompileContextPriv;
    friend class Context; 

    explicit PrecompileContext(sk_sp<SharedContext>);

    
    mutable SingleOwner fSingleOwner;
    sk_sp<SharedContext> fSharedContext;
};

}  

#endif 
