



























#ifndef mozilla_TaggedAnonymousMemory_h
#define mozilla_TaggedAnonymousMemory_h

#ifndef _WIN32

#  ifdef __wasi__
#    include <stdlib.h>
#  else
#    include <sys/mman.h>
#    include <sys/types.h>
#  endif  

#  include "mozilla/Types.h"  

#  ifdef __linux__

#    ifdef __cplusplus
extern "C" {
#    endif

MFBT_API void MozTagAnonymousMemory(const void* aPtr, size_t aLength,
                                    const char* aTag);

MFBT_API void* MozTaggedAnonymousMmap(void* aAddr, size_t aLength, int aProt,
                                      int aFlags, int aFd, off_t aOffset,
                                      const char* aTag);

#    ifdef __cplusplus
}  
#    endif

#  else

static inline void MozTagAnonymousMemory(const void* aPtr, size_t aLength,
                                         const char* aTag) {}

static inline void* MozTaggedAnonymousMmap(void* aAddr, size_t aLength,
                                           int aProt, int aFlags, int aFd,
                                           off_t aOffset, const char* aTag) {
#    ifdef __wasi__
  MOZ_CRASH("We don't use this memory for WASI right now.");
  return nullptr;
#    else
  return mmap(aAddr, aLength, aProt, aFlags, aFd, aOffset);
#    endif
}

#  endif

#endif

#endif
