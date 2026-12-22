






#ifndef SkTaskGroup_DEFINED
#define SkTaskGroup_DEFINED

#include "include/core/SkExecutor.h"
#include "include/core/SkTypes.h"
#include "include/private/SkNoncopyable.h"
#include "src/core/SkExecutors.h"
#include "src/partition_alloc/raw_ref.h"

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>



class SkTaskGroup : SkNoncopyable {
public:
    
    explicit SkTaskGroup(SkFunctionalExecutor& executor = SkFunctionalExecutors::GetDefault());
    ~SkTaskGroup() { this->wait(); }

    
    void add(std::function<void()> work, int workList = 0);

    
    
    bool done() const;

    
    void wait();

private:
    std::atomic<int32_t>   fPending;
    const raw_ref<SkFunctionalExecutor> fExecutor;
};

#endif
