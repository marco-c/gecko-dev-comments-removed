



#ifndef REF_PTR_UTILS_H
#define REF_PTR_UTILS_H

#include "mozilla/Atomics.h"

#include "BaseAlloc.h"




template <class T>
class MallocRefCounted {
 private:
  mutable mozilla::Atomic<uint32_t, mozilla::ReleaseAcquire> mRefCount;

 public:
  void AddRef() const {
    MOZ_ASSERT(int32_t(mRefCount) >= 0);
    ++mRefCount;
  }

  void Release() const {
    MOZ_ASSERT(int32_t(mRefCount) > 0);
    uint32_t count = --mRefCount;
    if (0 == count) {
      
      
      
      delete static_cast<const T*>(this);
    }
  }

  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  already_AddRefed<T> WeakPtrToRefPtr() {
    uint32_t count;
    do {
      count = mRefCount;
      if (count == 0) {
        return nullptr;
      }
    } while (!mRefCount.compareExchange(count, count + 1));
    return already_AddRefed<T>(reinterpret_cast<T*>(this));
  }
};

#endif 
