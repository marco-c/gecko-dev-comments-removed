






#include "include/core/SkExecutor.h"

#include "src/core/SkExecutors.h"

void SkExecutor::SetDefault(SkExecutor* executor) {
    SkFunctionalExecutors::SetDefault(executor);
}

template class SK_API SkExecutorBase<std::function<void()>>;
template class SK_API SkExecutorBase<SkExecutorCallbackWork>;
