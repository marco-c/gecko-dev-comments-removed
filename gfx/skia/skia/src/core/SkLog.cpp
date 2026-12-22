






#include "include/private/SkLog.h"
#include "include/utils/SkLogHandler.h"

#include <cstdarg>



#if !defined(SkLog)
void SkLog(SkLogPriority priority, const char format[], ...) {
    va_list args;
    va_start(args, format);

    if (auto handler = SkLogHandler::GetInstance()) {
        va_list args_copy;
        va_copy(args_copy, args);
        handler->onLog(priority, format, args_copy);
        va_end(args_copy);
    }

    SkLogVAList(priority, format, args);
    va_end(args);
}
#endif
