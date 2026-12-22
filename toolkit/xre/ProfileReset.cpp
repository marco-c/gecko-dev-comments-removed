



#include "nsIAppStartup.h"
#include "nsIFile.h"
#include "nsIToolkitProfile.h"
#include "nsIWindowWatcher.h"

#include "ProfileReset.h"

#include "nsDirectoryServiceDefs.h"
#include "nsDirectoryServiceUtils.h"
#include "nsPIDOMWindow.h"
#include "nsString.h"
#include "mozilla/Components.h"
#include "mozilla/intl/Localization.h"

#include "mozilla/SpinEventLoopUntil.h"

using namespace mozilla;

already_AddRefed<intl::Localization> CreateProfileStartupL10n() {
  nsTArray<nsCString> resIds = {
      "branding/brand.ftl"_ns,
      "toolkit/global/profileStartup.ftl"_ns,
  };
  return intl::Localization::Create(resIds, true);
}






nsresult ProfileResetCleanup(nsToolkitProfileService* aService,
                             nsIToolkitProfile* aOldProfile) {
  nsresult rv;
  nsCOMPtr<nsIFile> profileDir;
  rv = aOldProfile->GetRootDir(getter_AddRefs(profileDir));
  if (NS_FAILED(rv)) return rv;

  nsCOMPtr<nsIFile> profileLocalDir;
  rv = aOldProfile->GetLocalDir(getter_AddRefs(profileLocalDir));
  if (NS_FAILED(rv)) return rv;

  
  RefPtr<intl::Localization> l10n = CreateProfileStartupL10n();

  IgnoredErrorResult err;
  nsAutoCString resetBackupDirectoryName;
  l10n->FormatValueSync("profile-reset-backup-folder"_ns,
                        resetBackupDirectoryName, err);
  if (err.Failed() || resetBackupDirectoryName.IsEmpty()) {
    return NS_ERROR_FAILURE;
  }

  
  nsCOMPtr<nsIFile> backupDest, containerDest, profileDest;
  rv = NS_GetSpecialDirectory(NS_OS_DESKTOP_DIR, getter_AddRefs(backupDest));
  if (NS_FAILED(rv)) {
    
    rv = NS_GetSpecialDirectory(NS_OS_HOME_DIR, getter_AddRefs(backupDest));
    if (NS_FAILED(rv)) return rv;
  }

  
  backupDest->Clone(getter_AddRefs(containerDest));
  rv = containerDest->Append(NS_ConvertUTF8toUTF16(resetBackupDirectoryName));
  if (NS_FAILED(rv)) return rv;
  rv = containerDest->Create(nsIFile::DIRECTORY_TYPE, 0700);
  
  if (rv == NS_ERROR_FILE_ALREADY_EXISTS) {
    bool containerIsDir;
    rv = containerDest->IsDirectory(&containerIsDir);
    if (NS_FAILED(rv) || !containerIsDir) {
      return rv;
    }
  } else if (NS_FAILED(rv)) {
    return rv;
  }

  
  nsAutoString leafName;
  rv = profileDir->GetLeafName(leafName);
  if (NS_FAILED(rv)) return rv;

  
  containerDest->Clone(getter_AddRefs(profileDest));
  profileDest->Append(leafName);
  rv = profileDest->CreateUnique(nsIFile::DIRECTORY_TYPE, 0700);
  if (NS_FAILED(rv)) return rv;

  
  rv = profileDest->GetLeafName(leafName);
  if (NS_FAILED(rv)) return rv;

  
  rv = profileDest->Remove(false);
  if (NS_FAILED(rv)) return rv;

  
  
  nsCOMPtr<nsIWindowWatcher> windowWatcher(
      do_GetService(NS_WINDOWWATCHER_CONTRACTID));
  if (!windowWatcher) return NS_ERROR_FAILURE;

  nsCOMPtr<nsIAppStartup> appStartup(components::AppStartup::Service());
  if (!appStartup) return NS_ERROR_FAILURE;

  nsCOMPtr<mozIDOMWindowProxy> progressWindow;
  rv =
      windowWatcher->OpenWindow(nullptr, nsDependentCString(kResetProgressURL),
                                u"_blank"_ns, "centerscreen,chrome,titlebar"_ns,
                                nullptr, getter_AddRefs(progressWindow));
  if (NS_FAILED(rv)) return rv;

  
  nsCOMPtr<nsIThread> cleanupThread;
  rv = NS_NewNamedThread("ResetCleanup", getter_AddRefs(cleanupThread));
  if (NS_SUCCEEDED(rv)) {
    nsCOMPtr<nsIRunnable> runnable = new ProfileResetCleanupAsyncTask(
        profileDir, profileLocalDir, containerDest, leafName);
    cleanupThread->Dispatch(runnable, nsIThread::DISPATCH_NORMAL);
    

    
    SpinEventLoopUntil("xre:ProfileResetCreateBackup"_ns,
                       [&]() { return gProfileResetCleanupCompleted; });
  } else {
    gProfileResetCleanupCompleted = true;
    NS_WARNING("Cleanup thread creation failed");
    return rv;
  }
  
  
  if (const nsCOMPtr<nsPIDOMWindowOuter> piWindow =
          nsPIDOMWindowOuter::From(progressWindow)) {
    piWindow->Close();
  }

  return aService->ApplyResetProfile(aOldProfile);
}
