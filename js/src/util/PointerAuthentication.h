



#ifndef util_PointerAuthentication_h
#define util_PointerAuthentication_h

#include "mozilla/Attributes.h"

namespace js {




template <typename T>
MOZ_ALWAYS_INLINE T* StripInstructionPAC(T* ptr) {
#if defined(JS_PAC_RET) && defined(__aarch64__)
  
  
  asm("mov x30, %0\n"
      "hint #7\n"
      "mov %0, x30"
      : "+r"(ptr)
      :
      : "x30");
#endif
  return ptr;
}

}  

#endif  
