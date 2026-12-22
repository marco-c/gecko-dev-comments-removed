






#ifndef SkThreadID_DEFINED
#define SkThreadID_DEFINED

#include "include/private/SkAPI.h"
#include "include/private/SkDebug.h"

#include <cstdint>

typedef int64_t SkThreadID;


SkDEBUGCODE(SK_SPI) SkThreadID SkGetThreadID();

const SkThreadID kIllegalThreadID = 0;

#endif  
