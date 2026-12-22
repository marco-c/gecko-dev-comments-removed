






#ifndef SKSL_WGSLVALIDATOR
#define SKSL_WGSLVALIDATOR

#include <string>
#include <string_view>

namespace SkSL {

class ErrorReporter;
struct ShaderCaps;

bool ValidateWGSL(ErrorReporter& reporter,
                  const ShaderCaps& caps,
                  std::string_view wgsl,
                  std::string* warnings);
bool ValidateWGSLVerbose(ErrorReporter& reporter,
                         const ShaderCaps& caps,
                         std::string_view wgsl,
                         std::string* warnings);

}  

#endif
