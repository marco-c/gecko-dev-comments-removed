



#ifndef mozilla_security_lockstore_ProfileKek_h
#define mozilla_security_lockstore_ProfileKek_h

#include "mozilla/FunctionRef.h"
#include "mozilla/Maybe.h"
#include "mozilla/Result.h"
#include "nsError.h"
#include "nsLiteralString.h"
#include "nsStringFwd.h"

namespace mozilla::security::lockstore {

class LockstoreService;





constexpr auto kProfileKekId = "profile"_ns;
constexpr auto kProfilePasswordKek = "lockstore::kek::password:profile"_ns;
constexpr auto kProfileLocalKek = "lockstore::kek::local:profile"_ns;

enum class PrimaryPasswordSync {
  
  Unlock,
  
  Adopt,
};












Maybe<PrimaryPasswordSync> ChoosePrimaryPasswordSync(
    bool aKekExists, bool aKekUnlocked, FunctionRef<bool()> aTokenHasPassword);







bool SyncIsSkippable(PrimaryPasswordSync aSync);









bool SyncProfileKekAtStartup();














Result<nsCString, nsresult> GetActiveProfileKek(LockstoreService& aLockstore);

}  

#endif  
