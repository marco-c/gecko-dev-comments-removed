






#ifndef SKSL_CONTEXT
#define SKSL_CONTEXT

#include "include/private/SkAssert.h"
#include "src/partition_alloc/raw_ptr.h"
#include "src/partition_alloc/raw_ptr_exclusion.h"

namespace SkSL {

class BuiltinTypes;
class ErrorReporter;
class SymbolTable;
struct Module;
struct ProgramConfig;




class Context {
public:
    Context(const BuiltinTypes& types, ErrorReporter& errors);
    ~Context();

    
    
    RAW_PTR_EXCLUSION const BuiltinTypes& fTypes;

    
    raw_ptr<ProgramConfig, DanglingUntriaged> fConfig = nullptr;

    
    
    RAW_PTR_EXCLUSION ErrorReporter* fErrors;

    void setErrorReporter(ErrorReporter* e) {
        SkASSERT(e);
        fErrors = e;
    }

    
    raw_ptr<const Module> fModule = nullptr;

    
    
    raw_ptr<SymbolTable> fSymbolTable = nullptr;
};

}  

#endif
