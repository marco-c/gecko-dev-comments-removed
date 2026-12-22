






#include <cstdarg>
#include "include/private/SkDebug.h"
#include "include/private/SkFeatures.h"
#include "include/private/SkLoadUserConfig.h"
#include "include/private/SkLog.h"

#if !defined(SK_BUILD_FOR_WIN) && !defined(SK_BUILD_FOR_ANDROID)

#include <stdarg.h>
#include <stdio.h>

void SkLogVAList(SkLogPriority priority, const char format[], va_list args) {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-nonliteral"
    vfprintf(stderr, format, args);
#pragma GCC diagnostic pop
}
#endif  
