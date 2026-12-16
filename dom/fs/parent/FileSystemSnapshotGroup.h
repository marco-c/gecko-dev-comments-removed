



#ifndef DOM_FS_PARENT_FILESYSTEMSNAPSHOTGROUP_H_
#define DOM_FS_PARENT_FILESYSTEMSNAPSHOTGROUP_H_

#include "mozilla/Atomics.h"
#include "mozilla/Mutex.h"
#include "mozilla/RefPtr.h"
#include "nsISupportsImpl.h"
#include "nsTArray.h"

namespace mozilla::dom::fs {








class SnapshotState final {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(SnapshotState)

  SnapshotState() = default;

  nsresult Status() const { return mStatus; }

  void Invalidate(nsresult aStatus) {
    MOZ_ASSERT(NS_FAILED(aStatus));
    mStatus = aStatus;
  }

  
  bool IsUnused() const { return mRefCnt == 1; }

 private:
  ~SnapshotState() = default;

  Atomic<nsresult> mStatus{NS_OK};
};






class SnapshotGroup final {
 public:
  NS_INLINE_DECL_THREADSAFE_REFCOUNTING(SnapshotGroup)

  SnapshotGroup();

  void Add(RefPtr<SnapshotState> aState);

  void Invalidate(nsresult aStatus);

  bool IsEmpty();

 private:
  ~SnapshotGroup() = default;

  Mutex mMutex;
  nsTArray<RefPtr<SnapshotState>> mStates MOZ_GUARDED_BY(mMutex);
};

}  

#endif  
