






#ifndef SKSL_FUNCTIONCALL
#define SKSL_FUNCTIONCALL

#include "src/partition_alloc/raw_ptr_exclusion.h"
#include "src/sksl/SkSLDefines.h"
#include "src/sksl/SkSLPosition.h"
#include "src/sksl/ir/SkSLExpression.h"
#include "src/sksl/ir/SkSLIRNode.h"

#include <cstdint>
#include <memory>
#include <string>
#include <utility>

namespace SkSL {

class Context;
class FunctionDeclaration;
class Type;
enum class OperatorPrecedence : uint8_t;




class FunctionCall final : public Expression {
public:
    inline static constexpr Kind kIRNodeKind = Kind::kFunctionCall;

    FunctionCall(Position pos,
                 const Type* type,
                 const FunctionDeclaration* function,
                 ExpressionArray arguments,
                 uintptr_t stablePointer = 0)
            : INHERITED(pos, kIRNodeKind, type)
            , fFunction(*function)
            , fArguments(std::move(arguments))
            , fStablePointer(stablePointer ? stablePointer : reinterpret_cast<uintptr_t>(this)) {}

    
    
    static std::unique_ptr<Expression> Convert(const Context& context,
                                               Position pos,
                                               const FunctionDeclaration& function,
                                               ExpressionArray arguments);

    static std::unique_ptr<Expression> Convert(const Context& context,
                                               Position pos,
                                               std::unique_ptr<Expression> functionValue,
                                               ExpressionArray arguments);

    
    static std::unique_ptr<Expression> Make(const Context& context,
                                            Position pos,
                                            const Type* returnType,
                                            const FunctionDeclaration& function,
                                            ExpressionArray arguments);

    static const FunctionDeclaration* FindBestFunctionForCall(const Context& context,
                                                              const FunctionDeclaration* overloads,
                                                              const ExpressionArray& arguments);

    const FunctionDeclaration& function() const {
        return fFunction;
    }

    ExpressionArray& arguments() {
        return fArguments;
    }

    const ExpressionArray& arguments() const {
        return fArguments;
    }

    uintptr_t stablePointer() const {
        return fStablePointer;
    }

    std::unique_ptr<Expression> clone(Position pos) const override;

    std::string description(OperatorPrecedence) const override;

private:
    
    RAW_PTR_EXCLUSION const FunctionDeclaration& fFunction;
    ExpressionArray fArguments;

    
    
    uintptr_t fStablePointer = 0;

    using INHERITED = Expression;
};

}  

#endif
