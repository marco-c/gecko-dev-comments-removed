






#ifndef MacApplicationDelegate_h_
#define MacApplicationDelegate_h_

#include "nsTArray.h"
#include "nsStringFwd.h"

void EnsureUseCocoaDockAPI();
void SetupMacApplicationDelegate(bool* gRestartedByOS);
void ActivateMacAppAfterLaunch();
bool IsMacAppActivationPending();
void InitializeMacApp();
nsTArray<nsCString> TakeStartupURLs();
void RegisterEarlyUserDefaults();

#endif
