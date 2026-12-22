






#ifndef SkLogHandler_DEFINED
#define SkLogHandler_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/core/SkTypes.h"
#include "include/private/SkLogPriority.h"

#include <cstdarg>





class SK_API SkLogHandler : public SkRefCnt {
public:
    ~SkLogHandler() override = default;

    






    virtual void onLog(SkLogPriority priority, const char format[], va_list args) = 0;

    



    static bool SetInstance(sk_sp<SkLogHandler>);

    


    static sk_sp<SkLogHandler> GetInstance();

protected:
    SkLogHandler() = default;

private:
    SkLogHandler(const SkLogHandler&) = delete;
    SkLogHandler& operator=(const SkLogHandler&) = delete;
};

#endif 
