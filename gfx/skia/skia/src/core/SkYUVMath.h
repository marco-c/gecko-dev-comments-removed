






#ifndef SkYUVMath_DEFINED
#define SkYUVMath_DEFINED

#include "include/core/SkSpan.h"

enum SkYUVColorSpace : int;

void SkColorMatrix_RGB2YUV(SkYUVColorSpace, SkSpan<float, 20> m);
void SkColorMatrix_YUV2RGB(SkYUVColorSpace, SkSpan<float, 20> m);


void SkColorMatrix_DumpYUVMatrixTables();

#endif
