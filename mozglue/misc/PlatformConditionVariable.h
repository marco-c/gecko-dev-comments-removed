



#ifndef mozilla_ConditionVariable_h
#define mozilla_ConditionVariable_h

#include "mozilla/PlatformMutex.h"
#include "mozilla/TimeStamp.h"

#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
#  include "mozilla/Futex.h"
#elif !defined(__wasi__)
#  include <pthread.h>
#endif

namespace mozilla {

enum class CVStatus { NoTimeout, Timeout };

namespace detail {

class ConditionVariableImpl {
 public:
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
  constexpr ConditionVariableImpl() = default;
  ~ConditionVariableImpl() = default;
#else
  MFBT_API ConditionVariableImpl();
  MFBT_API ~ConditionVariableImpl();
#endif

  ConditionVariableImpl(const ConditionVariableImpl&) = delete;
  ConditionVariableImpl& operator=(const ConditionVariableImpl&) = delete;

  
  MFBT_API void notify_one();

  
  MFBT_API void notify_all();

  
  
  
  
  
  
  MFBT_API void wait(MutexImpl& lock);

  MFBT_API CVStatus wait_for(MutexImpl& lock,
                             const mozilla::TimeDuration& rel_time);

 private:
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
  Futex mFutex;
  
  
  std::atomic<uint32_t> mWaiters{0};
#elif !defined(__wasi__)
  pthread_cond_t mCond;
#endif
};

}  

}  

#endif  
