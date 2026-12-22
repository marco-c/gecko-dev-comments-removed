





#include "src/core/SkTaskGroup.h"

#include "include/core/SkExecutor.h"

#include <type_traits>
#include <utility>

SkTaskGroup::SkTaskGroup(SkFunctionalExecutor& executor) : fPending(0), fExecutor(executor) {}

void SkTaskGroup::add(std::function<void()> work, int workList) {
    fPending.fetch_add(+1, std::memory_order_relaxed);
    fExecutor->add([this, originalWork{std::move(work)}] {
                      originalWork();
                      fPending.fetch_add(-1, std::memory_order_release);
                  },
                  workList);
}

bool SkTaskGroup::done() const {
    return fPending.load(std::memory_order_acquire) == 0;
}

void SkTaskGroup::wait() {
    
    
    
    
    while (!this->done()) {
        fExecutor->borrow();
    }
}
