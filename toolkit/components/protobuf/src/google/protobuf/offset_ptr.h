






#ifndef GOOGLE_PROTOBUF_OFFSET_PTR_H__
#define GOOGLE_PROTOBUF_OFFSET_PTR_H__

#include <cstddef>
#include <cstdint>

#include "absl/base/optimization.h"


#include "google/protobuf/port_def.inc"

namespace google {
namespace protobuf {
namespace internal {

[[noreturn]] PROTOBUF_PRESERVE_ALL PROTOBUF_EXPORT void BasePointerOverflow(
    const void* ptr, const void* base) noexcept;
[[noreturn]] PROTOBUF_PRESERVE_ALL PROTOBUF_EXPORT void
BasePointerInvalidSelfReference() noexcept;
[[noreturn]] PROTOBUF_PRESERVE_ALL PROTOBUF_EXPORT void
BasePointerNonnullFailure() noexcept;










template <typename T, bool kAllowNull>
class BasePointer {
  
  
  static constexpr int32_t kNullOffset = 0;

 public:
  
  BasePointer() = default;

  
  BasePointer(const BasePointer&) = default;
  BasePointer& operator=(const BasePointer&) = default;

  BasePointer(T* ptr, const void* base) {
    if constexpr (kAllowNull) {
      if (ptr == nullptr) {
        offset_ = kNullOffset;
        return;
      }
      if (ABSL_PREDICT_FALSE(ptr == base)) {
        BasePointerInvalidSelfReference();
      }
    } else {
      if (ABSL_PREDICT_FALSE(ptr == nullptr)) {
        BasePointerNonnullFailure();
      }
    }

    ptrdiff_t diff = reinterpret_cast<const char*>(ptr) -
                     reinterpret_cast<const char*>(base);
    if (ABSL_PREDICT_FALSE(static_cast<int32_t>(diff) != diff)) {
      BasePointerOverflow(ptr, base);
    }

    offset_ = static_cast<int32_t>(diff);
  }

  
  
  T* Resolve(const void* base) const {
    if constexpr (kAllowNull) {
      if (offset_ == kNullOffset) return nullptr;
    }
    T* out = const_cast<T*>(reinterpret_cast<const T*>(
        reinterpret_cast<const char*>(base) + offset_));
    PROTOBUF_ASSUME(out != nullptr);
    return out;
  }

 private:
  int32_t offset_;
};






template <typename T, bool kAllowNull>
class OffsetPtr {
 public:
  using value_type = T;

  OffsetPtr() = default;

  
  OffsetPtr(const OffsetPtr&) = delete;
  OffsetPtr& operator=(const OffsetPtr&) = delete;

  
  

  T* get() const { return ptr_.Resolve(this); }
  operator T*() const { return get(); }  
  T* operator->() const { return get(); }

  OffsetPtr& operator=(T* value) {
    ptr_ = BasePointer<T, kAllowNull>(value, this);
    return *this;
  }

  OffsetPtr& operator=(std::nullptr_t) {
    static_assert(kAllowNull, "Can't accept null.");
    return *this = static_cast<T*>(nullptr);
  }

 private:
  BasePointer<T, kAllowNull> ptr_;
};

template <typename T>
using NullableOffsetPtr = OffsetPtr<T, true>;

template <typename T>
using NonnullOffsetPtr = OffsetPtr<T, false>;





template <typename T>
class OffsetProtoPtr {
 public:
  using value_type = T;

  OffsetProtoPtr() = default;

  
  OffsetProtoPtr(const OffsetProtoPtr&) = delete;
  OffsetProtoPtr& operator=(const OffsetProtoPtr&) = delete;

  
  

  T* get() const {
    T* value = ptr_.Resolve(this);
    return value == nullptr ? &T::default_instance() : value;
  }
  operator T*() const { return get(); }  
  T* operator->() const { return get(); }

  OffsetProtoPtr& operator=(T* value) {
    ptr_ = BasePointer<T, true>(
        value == &T::default_instance() ? nullptr : value, this);
    return *this;
  }

 private:
  BasePointer<T, true> ptr_;
};

}  
}  
}  

#include "google/protobuf/port_undef.inc"

#endif  
