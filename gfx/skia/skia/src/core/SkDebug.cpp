





#include "include/private/SkDebug.h"

#include <cstdarg>

#include "include/private/SkAssert.h" 
#include "include/private/SkAttributes.h" 
#include "include/private/SkLog.h"

#if defined(SK_BUILD_FOR_GOOGLE3)
void SkDebugfForDumpStackTrace(const char* data, void* unused) {
    SkDebugf("%s", data);
}
#endif

#if !defined(SkDebugf)
void SkDebugf(const char format[], ...) {
    va_list args;
    va_start(args, format);
    SkLogVAList(SkLogPriority::kDebug, format, args);
    va_end(args);
}
#endif
