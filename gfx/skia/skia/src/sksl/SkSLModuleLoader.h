






#ifndef SKSL_MODULELOADER
#define SKSL_MODULELOADER

#include "src/partition_alloc/raw_ref.h"
#include "src/sksl/SkSLBuiltinTypes.h"
#include <memory>

namespace SkSL {

class Compiler;
class Type;
struct Module;

using BuiltinTypePtr = const std::unique_ptr<Type> BuiltinTypes::*;





class ModuleLoader {
private:
    struct Impl;
    std::unique_ptr<Impl> fLocalImpl;
    const raw_ref<Impl> fModuleLoader;

public:
    ModuleLoader();
    ModuleLoader(ModuleLoader::Impl&);
    ~ModuleLoader();

    
    
    static ModuleLoader Get();

    
    const Module* rootModule();

    
    
    const Module* loadSharedModule(SkSL::Compiler* compiler);
    const Module* loadGPUModule(SkSL::Compiler* compiler);
    const Module* loadVertexModule(SkSL::Compiler* compiler);
    const Module* loadFragmentModule(SkSL::Compiler* compiler);
    const Module* loadComputeModule(SkSL::Compiler* compiler);
    const Module* loadGraphiteVertexModule(SkSL::Compiler* compiler);
    const Module* loadGraphiteFragmentModule(SkSL::Compiler* compiler);

    const Module* loadPublicModule(SkSL::Compiler* compiler);
    const Module* loadPrivateRTShaderModule(SkSL::Compiler* compiler);

    
    
    void addPublicTypeAliases(const SkSL::Module* module);
};

}  

#endif  
