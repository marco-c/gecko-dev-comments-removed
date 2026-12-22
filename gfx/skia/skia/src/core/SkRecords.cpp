






#include "src/core/SkRecords.h"

namespace SkRecords {
    TypedMatrix::TypedMatrix(const SkMatrix& matrix) : SkMatrix(matrix) {
        (void)this->getType();
    }
}  
