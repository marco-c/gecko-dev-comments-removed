






#ifndef SkExecutor_DEFINED
#define SkExecutor_DEFINED

#include "include/core/SkTypes.h"

#include <functional>
#include <utility>

template <typename WorkT>
class SkExecutorBase {
public:
    using WorkType = WorkT;

    virtual ~SkExecutorBase() = default;

    
    virtual void add(WorkT work, int ) { this->add(std::move(work)); }

    
    virtual void add(WorkT work) = 0;

    
    virtual void borrow() {}

protected:
    SkExecutorBase() = default;
    SkExecutorBase(const SkExecutorBase&) = delete;
    SkExecutorBase& operator=(const SkExecutorBase&) = delete;
};


extern template class SkExecutorBase<std::function<void()>>;


class SK_API SkExecutor : public SkExecutorBase<std::function<void()>> {
public:
    
    
    static void SetDefault(SkExecutor*);
};

using SkFunctionalExecutor = SkExecutor;


using SkExecutorCallbackContext = void*;
using SkExecutorCallbackFunction = void(*)(SkExecutorCallbackContext);

struct SkExecutorCallbackWork {
    SkExecutorCallbackFunction fCallback = nullptr;
    SkExecutorCallbackContext  fContext  = nullptr;
};

extern template class SkExecutorBase<SkExecutorCallbackWork>;

using SkCallbackExecutor = SkExecutorBase<SkExecutorCallbackWork>;

#endif 
