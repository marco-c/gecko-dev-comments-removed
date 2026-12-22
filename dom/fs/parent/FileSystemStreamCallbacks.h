



#ifndef DOM_FS_PARENT_FILESYSTEMSTREAMCALLBACKS_H_
#define DOM_FS_PARENT_FILESYSTEMSTREAMCALLBACKS_H_

#include "mozilla/RefPtr.h"
#include "mozilla/dom/quota/RemoteQuotaObjectParentTracker.h"
#include "nsIInterfaceRequestor.h"

namespace mozilla::dom {

namespace fs {
class SnapshotGroup;
}

class FileSystemStreamCallbacks : public nsIInterfaceRequestor,
                                  public quota::RemoteQuotaObjectParentTracker {
 public:
  FileSystemStreamCallbacks();

  NS_DECL_THREADSAFE_ISUPPORTS

  NS_DECL_NSIINTERFACEREQUESTOR

  void RegisterRemoteQuotaObjectParent(
      NotNull<quota::RemoteQuotaObjectParent*> aActor) override;

  void UnregisterRemoteQuotaObjectParent(
      NotNull<quota::RemoteQuotaObjectParent*> aActor) override;

  void BeforeRemoteWrite() override;

  
  
  void SetSnapshotGroup(RefPtr<fs::SnapshotGroup> aSnapshotGroup);

 protected:
  virtual ~FileSystemStreamCallbacks();

  quota::RemoteQuotaObjectParent* mRemoteQuotaObjectParent;
  RefPtr<fs::SnapshotGroup> mSnapshotGroup;
};

}  

#endif  
