






#include "google/protobuf/offset_ptr.h"

#include <cstddef>

#include "absl/log/absl_log.h"

namespace google {
namespace protobuf {
namespace internal {

void BasePointerInvalidSelfReference() noexcept {
  ABSL_LOG(FATAL) << "Nullable base pointer can't self reference.";
}

void BasePointerNonnullFailure() noexcept {
  ABSL_LOG(FATAL)
      << "Non-nullable base pointer constructed with a null pointer.";
}

void BasePointerOverflow(const void* ptr, const void* base) noexcept {
  ptrdiff_t diff =
      reinterpret_cast<const char*>(ptr) - reinterpret_cast<const char*>(base);
  ABSL_LOG(FATAL) << "Pointer out of scope for offset pointer: ptr=" << ptr
                  << " base=" << base << " diff=" << diff;
}

}  
}  
}  
