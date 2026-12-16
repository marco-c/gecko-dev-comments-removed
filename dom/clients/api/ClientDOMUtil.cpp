



#include "ClientDOMUtil.h"

#include "nsNetUtil.h"
#include "nsURLHelper.h"

namespace mozilla::dom {

already_AddRefed<nsIURI> ParseAndValidateClientURL(
    const nsAString& aURL, WorkerPrivate* aWorkerPrivate, ErrorResult& aRv) {
  MOZ_DIAGNOSTIC_ASSERT(aWorkerPrivate);
  aWorkerPrivate->AssertIsOnWorkerThread();

  NS_ConvertUTF16toUTF8 spec(aURL);

  
  
  
  
  
  
  
  bool shouldUseBaseURL = true;
  nsAutoCString scheme;
  if (NS_SUCCEEDED(net_ExtractURLScheme(spec, scheme)) &&
      scheme.LowerCaseEqualsLiteral("view-source")) {
    shouldUseBaseURL = false;
  }

  
  
  
  
  nsCOMPtr<nsIURI> uri;
  nsresult rv =
      NS_NewURI(getter_AddRefs(uri), spec, nullptr,
                shouldUseBaseURL ? aWorkerPrivate->GetBaseURI() : nullptr);

  
  if (NS_FAILED(rv)) {
    aRv.ThrowTypeError<MSG_INVALID_URL>(spec);
    return nullptr;
  }

  
  if (NS_IsAboutBlankAllowQueryAndFragment(uri)) {
    aRv.ThrowTypeError("\"about:blank\" is not allowed");
    return nullptr;
  }

  return uri.forget();
}

}  
