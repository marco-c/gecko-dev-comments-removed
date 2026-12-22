



#include "mozilla/intl/EncodingToLang.h"
#include "nsGkAtoms.h"
#include "nsLanguageAtomService.h"

using namespace mozilla;
using namespace mozilla::intl;











const mozilla::NotNull<const mozilla::Encoding*>*
    EncodingToLang::kEncodingsByRoughFrequency[] = {
#define _(encoding, lang) &encoding,
#include "EncodingsByFrequency.inc"
#undef _
};



nsAtom* EncodingToLang::sLangs[] = {
#define _(encoding, lang) lang,
#include "EncodingsByFrequency.inc"
#undef _
};

nsAtom* EncodingToLang::sLangsWithoutLocale[] = {
#define _(encoding, lang) lang,
#include "EncodingsByFrequency.inc"
#undef _
};


nsAtom* EncodingToLang::Lookup(NotNull<const mozilla::Encoding*> aEncoding,
                               bool aIgnoreLocale) {
  nsAtom** langs = aIgnoreLocale ? sLangsWithoutLocale : sLangs;
  
  
  unsigned int i = 0;
  for (; i < std::size(kEncodingsByRoughFrequency); i++) {
    if (*kEncodingsByRoughFrequency[i] == aEncoding) {
      return langs[i];
    }
  }
  MOZ_ASSERT(false, "The encoding is always supposed to be found in the array");
  return langs[0];
}


void EncodingToLang::Initialize() {
  sLangs[0] = nsLanguageAtomService::GetService()->GetLocaleLanguage();
  
  
  NS_ADDREF(sLangs[0]);
  for (size_t i = 1; i < std::size(sLangs); ++i) {
    if (!sLangs[i]) {
      sLangs[i] = sLangs[0];
    }
  }

  sLangsWithoutLocale[0] = nsGkAtoms::en_us;
  for (size_t i = 1; i < std::size(sLangsWithoutLocale); ++i) {
    if (!sLangsWithoutLocale[i]) {
      sLangsWithoutLocale[i] = sLangsWithoutLocale[0];
    }
  }
}


void EncodingToLang::Shutdown() { NS_RELEASE(sLangs[0]); }
