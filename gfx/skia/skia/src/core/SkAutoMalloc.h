






#ifndef SkAutoMalloc_DEFINED
#define SkAutoMalloc_DEFINED

#include "include/private/SkAlign.h"
#include "include/private/SkAssert.h"
#include "include/private/SkMalloc.h"
#include "include/private/SkNoncopyable.h"
#include "include/private/SkTemplates.h"

#include <array>
#include <cstddef>
#include <memory>






class [[nodiscard]] SkAutoMalloc : SkNoncopyable {
public:
    explicit SkAutoMalloc(size_t size = 0)
        : fPtr(size ? sk_malloc_throw(size) : nullptr), fSize(size) {}

    



    enum OnShrink {
        




        kAlloc_OnShrink,

        




        kReuse_OnShrink
    };

    


    void* reset(size_t size = 0, OnShrink shrink = kAlloc_OnShrink) {
        if (size != fSize && (size > fSize || kReuse_OnShrink != shrink)) {
            fPtr.reset(size ? sk_malloc_throw(size) : nullptr);
            fSize = size;
        }
        return fPtr.get();
    }

    


    void* get() { return fPtr.get(); }
    const void* get() const { return fPtr.get(); }

   



    void* release() {
        fSize = 0;
        return fPtr.release();
    }

private:
    struct WrapFree {
        void operator()(void* p) { sk_free(p); }
    };
    std::unique_ptr<void, WrapFree> fPtr;
    size_t fSize;  
};







template <size_t kSizeRequested> class [[nodiscard]] SkAutoSMalloc : SkNoncopyable {
public:
    



    SkAutoSMalloc() = default;

    



    explicit SkAutoSMalloc(size_t size) { this->reset(size); }

    




    void* get() const { return fHeap ? fHeap.get() : const_cast<std::byte*>(fStorage.data()); }

    




    void* reset(size_t size,
                SkAutoMalloc::OnShrink shrink = SkAutoMalloc::kAlloc_OnShrink,
                bool* didChangeAlloc = nullptr) {
        size = (size < kSize) ? kSize : size;
        bool alloc = size != fSize && (SkAutoMalloc::kAlloc_OnShrink == shrink || size > fSize);
        if (didChangeAlloc) {
            *didChangeAlloc = alloc;
        }
        if (alloc) {
            SkASSERT(fHeap || size != kSize);  
            fHeap.reset();
            if (size != kSize) {
                fHeap.reset(sk_malloc_throw(size));
            }
            fSize = size;
        }
        SkASSERT(fSize >= size && fSize >= kSize);
        SkASSERT(!fHeap || fSize > kSize);
        return this->get();
    }

private:
    
    static const size_t kSizeAlign4 = SkAlign4(kSizeRequested);
#if defined(SK_BUILD_FOR_GOOGLE3)
    
    
    static const size_t kMaxBytes = 4 * 1024;
    static const size_t kSize = kSizeRequested > kMaxBytes ? kMaxBytes : kSizeAlign4;
#else
    static const size_t kSize = kSizeAlign4;
#endif

    skia_private::UniqueVoidPtr fHeap;  
    size_t fSize = kSize;               
    alignas(std::max_align_t) std::array<std::byte, kSize> fStorage;
};


#endif
