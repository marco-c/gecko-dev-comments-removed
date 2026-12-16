



#ifndef mozilla_MemoryTelemetry_h
#define mozilla_MemoryTelemetry_h

#include <functional>

#include "mozilla/Maybe.h"
#include "mozilla/MozPromise.h"
#include "mozilla/Result.h"
#include "mozilla/TaskQueue.h"
#include "mozilla/TimeStamp.h"
#include "nsITimer.h"
#include "nsTArray.h"

class TimeStampWindow;

namespace mozilla {

namespace ipc {
enum class ResponseRejectReason;
}





class MemoryTelemetry final {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(MemoryTelemetry)

  static RefPtr<MemoryTelemetry> Create();

  
  static RefPtr<MemoryTelemetry> Get();

  nsresult GatherReports(
      const std::function<void()>& aCompletionCallback = nullptr);

  


  void DelayedInit();

  


  void Poke();

  nsresult Shutdown();

 private:
  MemoryTelemetry();
  ~MemoryTelemetry();

  static Result<uint32_t, nsresult> GetOpenTabsCount();

  using GatherPromise = MozPromise<Ok, nsresult, true>;

  RefPtr<GatherPromise> GatherTotalMemory();
  nsresult FinishGatheringTotalMemory(Maybe<int64_t> aTotalMemory,
                                      const nsTArray<int64_t>& aChildSizes);

  
  RefPtr<TaskQueue> mTaskQueue;

  
  
  bool mGathering = false;

  TimeStamp mLastRun{};
  TimeStamp mLastPoke{};
  UniquePtr<TimeStampWindow> mPokeWindow;
  nsCOMPtr<nsITimer> mTimer;

  
  bool mCanRun = false;
};

}  

#endif  
