






#ifndef SKSL_GRAPHITE_MODULES
#define SKSL_GRAPHITE_MODULES

namespace SkSL::Loader {
struct GraphiteModules {
    const char* fFragmentShader;
    const char* fVertexShader;
};





void LoadGraphiteModules();
void SetGraphiteModuleData(const GraphiteModules&);

}  

#endif  
