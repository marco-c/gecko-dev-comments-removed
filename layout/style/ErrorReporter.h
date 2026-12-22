





#ifndef mozilla_css_ErrorReporter_h_
#define mozilla_css_ErrorReporter_h_

#include "nsString.h"

struct nsCSSToken;
class nsIURI;

namespace mozilla {
class StyleSheet;

namespace dom {
class Document;
}

namespace css {

class Loader;


class MOZ_STACK_CLASS ErrorReporter final {
 public:
  explicit ErrorReporter(uint64_t aInnerWindowId);
  ~ErrorReporter();

  static void ReleaseGlobals();
  static void EnsureGlobalsInitialized() {
    if (MOZ_UNLIKELY(!sInitialized)) {
      InitGlobals();
    }
  }

  static bool ShouldReportErrors(const dom::Document&);
  static bool ShouldReportErrors(const StyleSheet*, const Loader*);
  static uint64_t FindInnerWindowId(const StyleSheet*, const Loader*);

  void OutputError(const nsACString& aSelectors, uint32_t aLineNumber,
                   uint32_t aColNumber, nsIURI* aURI);

  

  
  void ReportUnexpected(const char* aL10nId);
  
  
  void ReportUnexpectedUnescaped(const char* aL10nId, const nsACString& aParam);

 private:
  void AddMessage(const char* aL10nId, const nsACString* aParam);
  void AddToError(const nsString& aErrorText);
  static void InitGlobals();

  static bool sInitialized;
  static bool sReportErrors;

  nsString mError;
  const uint64_t mInnerWindowId;
};

}  
}  

#endif  
