






#ifndef SkOnlyStackAllocatable_DEFINED
#define SkOnlyStackAllocatable_DEFINED

#include <stddef.h>












#define SK_ONLY_STACK_ALLOCATABLE                            \
    using IsStackAllocatedTypeMarker [[maybe_unused]] = int; \
    void* operator new(size_t) = delete;                     \
    void* operator new[](size_t) = delete

#endif
