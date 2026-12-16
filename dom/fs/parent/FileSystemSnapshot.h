



#ifndef DOM_FS_PARENT_FILESYSTEMSNAPSHOT_H_
#define DOM_FS_PARENT_FILESYSTEMSNAPSHOT_H_

#include "mozilla/Atomics.h"
#include "mozilla/RefPtr.h"
#include "mozilla/dom/FileBlobImpl.h"
#include "nsCOMPtr.h"
#include "nsICloneableInputStream.h"
#include "nsIInputStream.h"
#include "nsISeekableStream.h"

class nsIFile;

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













class SnapshotInputStream final : public nsIInputStream,
                                  public nsICloneableInputStream,
                                  public nsISeekableStream {
 public:
  NS_DECL_THREADSAFE_ISUPPORTS
  NS_DECL_NSIINPUTSTREAM
  NS_DECL_NSICLONEABLEINPUTSTREAM
  NS_DECL_NSISEEKABLESTREAM
  NS_DECL_NSITELLABLESTREAM

  
  SnapshotInputStream(nsIInputStream* aInner, RefPtr<SnapshotState> aState);

 private:
  SnapshotInputStream(nsIInputStream* aInner, RefPtr<SnapshotState> aState,
                      nsresult aStatus);

  ~SnapshotInputStream() = default;

  const nsCOMPtr<nsIInputStream> mInner;
  const RefPtr<SnapshotState> mState;
  
  const nsresult mStatus;
};

class SnapshotBlobImpl final : public FileBlobImpl {
 public:
  SnapshotBlobImpl(nsIFile* aFile, const nsAString& aName,
                   const nsAString& aContentType, uint64_t aLength,
                   int64_t aLastModifiedMilliSeconds,
                   RefPtr<SnapshotState> aState);

  void CreateInputStream(nsIInputStream** aStream,
                         ErrorResult& aRv) const override;

  void GetBlobImplType(nsAString& aBlobImplType) const override;

 private:
  ~SnapshotBlobImpl() override = default;

  const RefPtr<SnapshotState> mState;
};

}  

#endif  
