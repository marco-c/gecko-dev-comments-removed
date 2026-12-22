






#ifndef SkConvertPixelsWithColorMatrix_DEFINED
#define SkConvertPixelsWithColorMatrix_DEFINED

#include "include/private/SkAPI.h"

class SkColorMatrix;
class SkPixmap;







SK_API bool SkConvertPixelsWithColorMatrix(const SkPixmap& src,
                                           const SkColorMatrix* srcMatrix,
                                           const SkPixmap& dst,
                                           const SkColorMatrix* dstMatrix);

#endif  
