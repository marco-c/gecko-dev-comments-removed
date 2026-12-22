






#ifndef SRC_PARTITION_ALLOC_NOOP_RAW_PTR_H_
#define SRC_PARTITION_ALLOC_NOOP_RAW_PTR_H_








#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <memory>
#include <type_traits>
#include <utility>
#include "src/partition_alloc/raw_ptr_exclusion.h"





#if defined(__clang__)
#define SK_PA_TRIVIAL_ABI [[clang::trivial_abi]]
#else
#define SK_PA_TRIVIAL_ABI
#endif

#if defined(_MSC_VER)
#define SK_PA_ALWAYS_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#define SK_PA_ALWAYS_INLINE __attribute__((always_inline)) inline
#else
#define SK_PA_ALWAYS_INLINE inline
#endif

namespace partition_alloc::internal {
using RawPtrTraits = int;





template <typename Z>
static constexpr bool is_offset_type = std::is_integral_v<Z> && sizeof(Z) <= sizeof(ptrdiff_t);











template <typename T, RawPtrTraits Traits = 0> class SK_PA_TRIVIAL_ABI raw_ptr {
public:
    using sk_is_trivially_relocatable = std::true_type;

    SK_PA_ALWAYS_INLINE constexpr raw_ptr() noexcept = default;
    SK_PA_ALWAYS_INLINE constexpr raw_ptr(const raw_ptr&) noexcept = default;

    
    SK_PA_ALWAYS_INLINE constexpr raw_ptr(std::nullptr_t) noexcept {}

    
    SK_PA_ALWAYS_INLINE constexpr raw_ptr(T* p) noexcept : wrapped_ptr_(p) {}

    
    template <typename U,
              typename Unused = std::enable_if_t<std::is_convertible_v<U*, T*> &&
                                                 !std::is_void_v<typename std::remove_cv<T>::type>>>
    SK_PA_ALWAYS_INLINE constexpr raw_ptr(const raw_ptr<U, Traits>& ptr) noexcept
            : wrapped_ptr_(ptr.get()) {}

    
    template <typename U,
              typename Unused = std::enable_if_t<std::is_convertible_v<U*, T*> &&
                                                 !std::is_void_v<typename std::remove_cv<T>::type>>>
    SK_PA_ALWAYS_INLINE constexpr raw_ptr(raw_ptr<U, Traits>&& ptr) noexcept
            : wrapped_ptr_(ptr.wrapped_ptr_) {
        
        
        ptr.wrapped_ptr_ = nullptr;
    }

    SK_PA_ALWAYS_INLINE constexpr raw_ptr(raw_ptr&& ptr) noexcept
            : wrapped_ptr_(ptr.wrapped_ptr_) {
        ptr.wrapped_ptr_ = nullptr;
    }

    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator=(std::nullptr_t) noexcept {
        wrapped_ptr_ = nullptr;
        return *this;
    }

    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator=(T* p) noexcept {
        wrapped_ptr_ = p;
        return *this;
    }
    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator=(const raw_ptr&) noexcept = default;

    
    template <typename U,
              typename Unused = std::enable_if_t<std::is_convertible_v<U*, T*> &&
                                                 !std::is_void_v<typename std::remove_cv<T>::type>>>
    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator=(const raw_ptr<U, Traits>& ptr) noexcept {
        wrapped_ptr_ = ptr.wrapped_ptr_;
        return *this;
    }

    template <typename U,
              typename Unused = std::enable_if_t<std::is_convertible_v<U*, T*> &&
                                                 !std::is_void_v<typename std::remove_cv<T>::type>>>
    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator=(raw_ptr<U, Traits>&& ptr) noexcept {
        wrapped_ptr_ = ptr.wrapped_ptr_;
        ptr.wrapped_ptr_ = nullptr;
        return *this;
    }

    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator=(raw_ptr&& ptr) noexcept {
        if (this != &ptr) {
            wrapped_ptr_ = ptr.wrapped_ptr_;
            ptr.wrapped_ptr_ = nullptr;
        }
        return *this;
    }

    SK_PA_ALWAYS_INLINE constexpr explicit operator bool() const {
        return static_cast<bool>(wrapped_ptr_);
    }

    template <typename U = T,
              typename Unused = std::enable_if_t<!std::is_void_v<typename std::remove_cv<U>::type>>>
    SK_PA_ALWAYS_INLINE constexpr U& operator*() const {
        return *wrapped_ptr_;
    }
    SK_PA_ALWAYS_INLINE constexpr T* operator->() const { return wrapped_ptr_; }

    
    SK_PA_ALWAYS_INLINE constexpr operator T*() const { return wrapped_ptr_; }

    template <typename U> SK_PA_ALWAYS_INLINE constexpr explicit operator U*() const {
        
        
        return static_cast<U*>(wrapped_ptr_);
    }

    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator++() {
        wrapped_ptr_++;
        return *this;
    }
    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator--() {
        wrapped_ptr_--;
        return *this;
    }
    SK_PA_ALWAYS_INLINE constexpr raw_ptr operator++(int ) {
        return wrapped_ptr_++;
    }
    SK_PA_ALWAYS_INLINE constexpr raw_ptr operator--(int ) {
        return wrapped_ptr_--;
    }
    template <typename Z, typename = std::enable_if_t<partition_alloc::internal::is_offset_type<Z>>>
    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator+=(Z delta) {
        wrapped_ptr_ += delta;
        return *this;
    }
    template <typename Z, typename = std::enable_if_t<partition_alloc::internal::is_offset_type<Z>>>
    SK_PA_ALWAYS_INLINE constexpr raw_ptr& operator-=(Z delta) {
        wrapped_ptr_ -= delta;
        return *this;
    }

    template <
            typename Z,
            typename U = T,
            typename Unused = std::enable_if_t<!std::is_void_v<typename std::remove_cv<U>::type> &&
                                               partition_alloc::internal::is_offset_type<Z>>>
    SK_PA_ALWAYS_INLINE constexpr U& operator[](Z delta) const {
        return wrapped_ptr_[delta];
    }

    
    
    
    SK_PA_ALWAYS_INLINE constexpr void ClearAndDelete() noexcept { delete ExtractAsDangling(); }
    SK_PA_ALWAYS_INLINE constexpr void ClearAndDeleteArray() noexcept { delete[] ExtractAsDangling(); }

    
    
    
    
    
    
    
    
    
    
    
    
    
    SK_PA_ALWAYS_INLINE constexpr raw_ptr<T, Traits> ExtractAsDangling() noexcept {
        T* ptr = wrapped_ptr_;
        wrapped_ptr_ = nullptr;
        return raw_ptr(ptr);
    }

    
    
    
    
    

    
    
    
    
    
    template <typename U, typename V, RawPtrTraits R1, RawPtrTraits R2>
    friend bool operator==(const raw_ptr<U, R1>& lhs, const raw_ptr<V, R2>& rhs);
    template <typename U, typename V, RawPtrTraits R1, RawPtrTraits R2>
    friend bool operator!=(const raw_ptr<U, R1>& lhs, const raw_ptr<V, R2>& rhs);
    template <typename U, typename V, RawPtrTraits R1, RawPtrTraits R2>
    friend bool operator<(const raw_ptr<U, R1>& lhs, const raw_ptr<V, R2>& rhs);
    template <typename U, typename V, RawPtrTraits R1, RawPtrTraits R2>
    friend bool operator>(const raw_ptr<U, R1>& lhs, const raw_ptr<V, R2>& rhs);
    template <typename U, typename V, RawPtrTraits R1, RawPtrTraits R2>
    friend bool operator<=(const raw_ptr<U, R1>& lhs, const raw_ptr<V, R2>& rhs);
    template <typename U, typename V, RawPtrTraits R1, RawPtrTraits R2>
    friend bool operator>=(const raw_ptr<U, R1>& lhs, const raw_ptr<V, R2>& rhs);

    
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator==(const raw_ptr& lhs, U* rhs) {
        return lhs.wrapped_ptr_ == rhs;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator!=(const raw_ptr& lhs, U* rhs) {
        return !(lhs == rhs);
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator==(U* lhs, const raw_ptr& rhs) {
        return rhs == lhs;  
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator!=(U* lhs, const raw_ptr& rhs) {
        return rhs != lhs;  
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator<(const raw_ptr& lhs, U* rhs) {
        return lhs.wrapped_ptr_ < rhs;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator<=(const raw_ptr& lhs, U* rhs) {
        return lhs.wrapped_ptr_ <= rhs;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator>(const raw_ptr& lhs, U* rhs) {
        return lhs.wrapped_ptr_ > rhs;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator>=(const raw_ptr& lhs, U* rhs) {
        return lhs.wrapped_ptr_ >= rhs;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator<(U* lhs, const raw_ptr& rhs) {
        return lhs < rhs.wrapped_ptr_;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator<=(U* lhs, const raw_ptr& rhs) {
        return lhs <= rhs.wrapped_ptr_;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator>(U* lhs, const raw_ptr& rhs) {
        return lhs > rhs.wrapped_ptr_;
    }
    template <typename U> SK_PA_ALWAYS_INLINE friend bool operator>=(U* lhs, const raw_ptr& rhs) {
        return lhs >= rhs.wrapped_ptr_;
    }

    
    SK_PA_ALWAYS_INLINE friend bool operator==(const raw_ptr& lhs, std::nullptr_t) { return !lhs; }
    SK_PA_ALWAYS_INLINE friend bool operator!=(const raw_ptr& lhs, std::nullptr_t) {
        return !!lhs;  
    }
    SK_PA_ALWAYS_INLINE friend bool operator==(std::nullptr_t, const raw_ptr& rhs) { return !rhs; }
    SK_PA_ALWAYS_INLINE friend bool operator!=(std::nullptr_t, const raw_ptr& rhs) {
        return !!rhs;  
    }

    SK_PA_ALWAYS_INLINE friend constexpr void swap(raw_ptr& lhs, raw_ptr& rhs) noexcept {
        std::swap(lhs.wrapped_ptr_, rhs.wrapped_ptr_);
    }

    
    
    
    SK_PA_ALWAYS_INLINE constexpr T* get() const { return wrapped_ptr_; }

private:
    
    
    
    
    
    RAW_PTR_EXCLUSION T* wrapped_ptr_ = nullptr;

    template <typename U, RawPtrTraits R> friend class raw_ptr;
};

template <typename U, typename V, RawPtrTraits Traits1, RawPtrTraits Traits2>
SK_PA_ALWAYS_INLINE bool operator==(const raw_ptr<U, Traits1>& lhs, const raw_ptr<V, Traits2>& rhs) {
    return lhs.wrapped_ptr_ == rhs.wrapped_ptr_;
}

template <typename U, typename V, RawPtrTraits Traits1, RawPtrTraits Traits2>
SK_PA_ALWAYS_INLINE bool operator!=(const raw_ptr<U, Traits1>& lhs, const raw_ptr<V, Traits2>& rhs) {
    return !(lhs == rhs);
}

template <typename U, typename V, RawPtrTraits Traits1, RawPtrTraits Traits2>
SK_PA_ALWAYS_INLINE bool operator<(const raw_ptr<U, Traits1>& lhs, const raw_ptr<V, Traits2>& rhs) {
    return lhs.wrapped_ptr_ < rhs.wrapped_ptr_;
}

template <typename U, typename V, RawPtrTraits Traits1, RawPtrTraits Traits2>
SK_PA_ALWAYS_INLINE bool operator>(const raw_ptr<U, Traits1>& lhs, const raw_ptr<V, Traits2>& rhs) {
    return lhs.wrapped_ptr_ > rhs.wrapped_ptr_;
}

template <typename U, typename V, RawPtrTraits Traits1, RawPtrTraits Traits2>
SK_PA_ALWAYS_INLINE bool operator<=(const raw_ptr<U, Traits1>& lhs, const raw_ptr<V, Traits2>& rhs) {
    return lhs.wrapped_ptr_ <= rhs.wrapped_ptr_;
}

template <typename U, typename V, RawPtrTraits Traits1, RawPtrTraits Traits2>
SK_PA_ALWAYS_INLINE bool operator>=(const raw_ptr<U, Traits1>& lhs, const raw_ptr<V, Traits2>& rhs) {
    return lhs.wrapped_ptr_ >= rhs.wrapped_ptr_;
}

}  

using partition_alloc::internal::raw_ptr;
using partition_alloc::internal::RawPtrTraits;
constexpr RawPtrTraits DisableDanglingPtrDetection = 1 << 0;
constexpr RawPtrTraits DanglingUntriaged = 1 << 0;
constexpr RawPtrTraits LeakedDanglingUntriaged = 1 << 0;
constexpr RawPtrTraits AllowPtrArithmetic = 1 << 1;

namespace std {



template <typename T, RawPtrTraits Traits> struct less<raw_ptr<T, Traits>> {
    using is_transparent = void;

    bool operator()(const raw_ptr<T, Traits>& lhs, const raw_ptr<T, Traits>& rhs) const {
        return lhs < rhs;
    }
    bool operator()(T* lhs, const raw_ptr<T, Traits>& rhs) const { return lhs < rhs; }
    bool operator()(const raw_ptr<T, Traits>& lhs, T* rhs) const { return lhs < rhs; }
};

template <typename T, RawPtrTraits Traits> struct hash<raw_ptr<T, Traits>> {
    typedef raw_ptr<T, Traits> argument_type;
    typedef std::size_t result_type;
    result_type operator()(argument_type const& ptr) const { return hash<T*>()(ptr.get()); }
};



template <typename T, RawPtrTraits Traits> struct iterator_traits<raw_ptr<T, Traits>> {
    using difference_type = ptrdiff_t;
    using value_type = std::remove_cv_t<T>;
    using pointer = T*;
    using reference = T&;
    using iterator_category = std::random_access_iterator_tag;
};






template <typename T, RawPtrTraits Traits> struct pointer_traits<raw_ptr<T, Traits>> {
    using pointer = raw_ptr<T, Traits>;
    using element_type = T;
    using difference_type = ptrdiff_t;

    template <typename U> using rebind = ::raw_ptr<U, Traits>;

    static constexpr pointer pointer_to(element_type& r) noexcept { return pointer(&r); }
    static constexpr element_type* to_address(pointer p) noexcept { return p.get(); }
};

}  

#endif  
