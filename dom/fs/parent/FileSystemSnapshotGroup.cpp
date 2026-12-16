



#include "FileSystemSnapshotGroup.h"

namespace mozilla::dom::fs {

SnapshotGroup::SnapshotGroup() : mMutex("SnapshotGroup::mMutex") {}

void SnapshotGroup::Add(RefPtr<SnapshotState> aState) {
  MOZ_ASSERT(aState);

  MutexAutoLock lock(mMutex);
  mStates.RemoveElementsBy(
      [](const auto& aOther) { return aOther->IsUnused(); });
  mStates.AppendElement(std::move(aState));
}

void SnapshotGroup::Invalidate(nsresult aStatus) {
  MutexAutoLock lock(mMutex);
  for (const auto& state : mStates) {
    state->Invalidate(aStatus);
  }
  mStates.Clear();
}

bool SnapshotGroup::IsEmpty() {
  MutexAutoLock lock(mMutex);
  return mStates.IsEmpty();
}

}  
