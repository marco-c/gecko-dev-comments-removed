


#include "include/private/SkContainers.h"

#include "include/private/SkAlign.h"
#include "include/private/SkAssert.h"
#include "include/private/SkMalloc.h"
#include "include/private/SkTo.h"

#include <algorithm>
#include <cstddef>

SkSpan<std::byte> SkContainerAllocator::allocate(int capacity, double growthFactor) {
    SkASSERT(capacity >= 0);
    SkASSERT(growthFactor >= 1.0);
    SkASSERT_RELEASE(capacity <= fMaxCapacity);

    if (growthFactor > 1.0 && capacity > 0) {
        capacity = this->growthFactorCapacity(capacity, growthFactor);
    }

    return sk_allocate_throw(capacity * fSizeOfT);
}

size_t SkContainerAllocator::roundUpCapacity(int64_t capacity) const {
    SkASSERT(capacity >= 0);

    
    if (capacity < fMaxCapacity - kCapacityMultiple) {
        return SkAlignTo(capacity, kCapacityMultiple);
    }

    return SkToSizeT(fMaxCapacity);
}

size_t SkContainerAllocator::growthFactorCapacity(int capacity, double growthFactor) const {
    SkASSERT(capacity >= 0);
    SkASSERT(growthFactor >= 1.0);
    
    
    const int64_t capacityGrowth = static_cast<int64_t>(capacity * growthFactor);

    
    return this->roundUpCapacity(capacityGrowth);
}

SkSpan<std::byte> sk_allocate_canfail(size_t size) {
    if (size == 0) {
        return {};
    }
    const size_t adjustedSize = sk_malloc_good_size(size);
    void* ptr = sk_malloc_canfail(adjustedSize);
    return SkSpan(static_cast<std::byte*>(ptr), ptr ? adjustedSize : 0);
}

SkSpan<std::byte> sk_allocate_throw(size_t size) {
    if (size == 0) {
        return {};
    }
    const size_t adjustedSize = sk_malloc_good_size(size);
    void* ptr = sk_malloc_throw(adjustedSize);
    SkASSERT_RELEASE(ptr); 
    return SkSpan(static_cast<std::byte*>(ptr), adjustedSize);
}

void sk_report_container_overflow_and_die() {
    SK_ABORT("Requested capacity is too large.");
}
