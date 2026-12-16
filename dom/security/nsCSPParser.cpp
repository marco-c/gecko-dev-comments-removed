



#include "nsCSPParser.h"

#include <cstdint>

#include "mozilla/Preferences.h"
#include "mozilla/StaticPrefs_security.h"
#include "mozilla/dom/Document.h"
#include "mozilla/dom/TrustedTypesConstants.h"
#include "nsCOMPtr.h"
#include "nsCSPUtils.h"
#include "nsContentUtils.h"
#include "nsIPrincipal.h"
#include "nsIScriptError.h"
#include "nsNetUtil.h"
#include "nsReadableUtils.h"
#include "nsServiceManagerUtils.h"
#include "nsUnicharUtils.h"

using namespace mozilla;
using namespace mozilla::dom;

static LogModule* GetCspParserLog() {
  static LazyLogModule gCspParserPRLog("CSPParser");
  return gCspParserPRLog;
}

#define CSPPARSERLOG(args) \
  MOZ_LOG(GetCspParserLog(), mozilla::LogLevel::Debug, args)
#define CSPPARSERLOGENABLED() \
  MOZ_LOG_TEST(GetCspParserLog(), mozilla::LogLevel::Debug)

static const uint32_t kSubHostPathCharacterCutoff = 512;

static const char* const kHashSourceValidFns[] = {"sha256", "sha384", "sha512"};



nsCSPParser::nsCSPParser(policyTokens& aTokens, nsIURI* aSelfURI,
                         nsCSPContext* aCSPContext, bool aDeliveredViaMetaTag,
                         bool aSuppressLogMessages)
    : mCurChar(nullptr),
      mEndChar(nullptr),
      mHasHashOrNonce(false),
      mHasUrlHash(false),
      mHasAnyUnsafeEval(false),
      mStrictDynamic(false),
      mUnsafeInlineKeywordSrc(nullptr),
      mChildSrc(nullptr),
      mFrameSrc(nullptr),
      mWorkerSrc(nullptr),
      mScriptSrc(nullptr),
      mStyleSrc(nullptr),
      mParsingFrameAncestorsDir(false),
      mOriginOnly(false),
      mTokens(aTokens.Clone()),
      mSelfURI(aSelfURI),
      mPolicy(nullptr),
      mCSPContext(aCSPContext),
      mDeliveredViaMetaTag(aDeliveredViaMetaTag),
      mSuppressLogMessages(aSuppressLogMessages) {
  CSPPARSERLOG(("nsCSPParser::nsCSPParser"));
}

nsCSPParser::~nsCSPParser() { CSPPARSERLOG(("nsCSPParser::~nsCSPParser")); }

static bool isCharacterToken(char16_t aSymbol) {
  return (aSymbol >= 'a' && aSymbol <= 'z') ||
         (aSymbol >= 'A' && aSymbol <= 'Z');
}

bool isNumberToken(char16_t aSymbol) {
  return (aSymbol >= '0' && aSymbol <= '9');
}

bool isValidHexDig(char16_t aHexDig) {
  return (isNumberToken(aHexDig) || (aHexDig >= 'A' && aHexDig <= 'F') ||
          (aHexDig >= 'a' && aHexDig <= 'f'));
}

bool isGroupDelim(char16_t aSymbol) {
  return (aSymbol == '{' || aSymbol == '}' || aSymbol == ',' ||
          aSymbol == '/' || aSymbol == ':' || aSymbol == ';' ||
          aSymbol == '<' || aSymbol == '=' || aSymbol == '>' ||
          aSymbol == '?' || aSymbol == '@' || aSymbol == '[' ||
          aSymbol == '\\' || aSymbol == ']' || aSymbol == '"');
}

bool nsCSPParser::isValidBase64Value(const nsAString& aValue) {
  
  

  const char16_t* cur = aValue.BeginReading();
  const char16_t* end = aValue.EndReading();

  
  if (end > cur && *(end - 1) == EQUALS) end--;
  if (end > cur && *(end - 1) == EQUALS) end--;

  
  if (end == cur) {
    return false;
  }

  
  for (; cur < end; ++cur) {
    if (!(isCharacterToken(*cur) || isNumberToken(*cur) || *cur == PLUS ||
          *cur == SLASH || *cur == DASH || *cur == UNDERLINE)) {
      return false;
    }
  }

  return true;
}

void nsCSPParser::resetCurChar(const nsAString& aToken) {
  mCurChar = aToken.BeginReading();
  mEndChar = aToken.EndReading();
  resetCurValue();
}




bool nsCSPParser::atEndOfPath() {
  return (atEnd() || peek(QUESTIONMARK) || peek(NUMBER_SIGN));
}


bool nsCSPParser::atValidUnreservedChar() {
  return (peek(isCharacterToken) || peek(isNumberToken) || peek(DASH) ||
          peek(DOT) || peek(UNDERLINE) || peek(TILDE));
}







bool nsCSPParser::atValidSubDelimChar() {
  return (peek(EXCLAMATION) || peek(DOLLAR) || peek(AMPERSAND) ||
          peek(SINGLEQUOTE) || peek(OPENBRACE) || peek(CLOSINGBRACE) ||
          peek(WILDCARD) || peek(PLUS) || peek(EQUALS));
}


bool nsCSPParser::atValidPctEncodedChar() {
  const char16_t* pctCurChar = mCurChar;

  if ((pctCurChar + 2) >= mEndChar) {
    
    return false;
  }

  
  
  if (PERCENT_SIGN != *pctCurChar || !isValidHexDig(*(pctCurChar + 1)) ||
      !isValidHexDig(*(pctCurChar + 2))) {
    return false;
  }
  return true;
}



bool nsCSPParser::atValidPathChar() {
  return (atValidUnreservedChar() || atValidSubDelimChar() ||
          atValidPctEncodedChar() || peek(COLON) || peek(ATSYMBOL));
}

void nsCSPParser::logWarningErrorToConsole(
    uint32_t aSeverityFlag, const nsACString& aL10nId,
    const nsTArray<mozilla::intl::FluentArg>& aArgs) {
  CSPPARSERLOG(("nsCSPParser::logWarningErrorToConsole: %s",
                PromiseFlatCString(aL10nId).get()));

  if (mSuppressLogMessages) {
    return;
  }

  
  
  mCSPContext->logToConsole(aL10nId, aArgs,
                            ""_ns,           
                            u""_ns,          
                            0,               
                            1,               
                            aSeverityFlag);  
}

bool nsCSPParser::hostChar() {
  if (atEnd()) {
    return false;
  }
  return accept(isCharacterToken) || accept(isNumberToken) || accept(DASH);
}


bool nsCSPParser::schemeChar() {
  if (atEnd()) {
    return false;
  }
  return accept(isCharacterToken) || accept(isNumberToken) || accept(PLUS) ||
         accept(DASH) || accept(DOT);
}


bool nsCSPParser::port() {
  CSPPARSERLOG(("nsCSPParser::port, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  accept(COLON);

  
  
  
  resetCurValue();

  
  if (accept(WILDCARD)) {
    return true;
  }

  
  if (!accept(isNumberToken)) {
    logWarningErrorToConsole(nsIScriptError::warningFlag, "csp-invalid-port"_ns,
                             {{"source"_ns, mCurToken}});
    return false;
  }
  
  while (accept(isNumberToken)) { 
  }
  return true;
}

bool nsCSPParser::subPath(nsCSPHostSrc* aCspHost) {
  CSPPARSERLOG(("nsCSPParser::subPath, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  
  
  uint32_t charCounter = 0;

  while (!atEndOfPath()) {
    if (peek(SLASH)) {
      aCspHost->appendPath(mCurValue);
      
      
      
      resetCurValue();
    } else if (!atValidPathChar()) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-invalid-source"_ns,
                               {{"source"_ns, mCurToken}});
      return false;
    }
    
    
    
    if (peek(PERCENT_SIGN)) {
      advance();
      advance();
    }
    advance();
    if (++charCounter > kSubHostPathCharacterCutoff) {
      return false;
    }
  }
  aCspHost->appendPath(mCurValue);
  resetCurValue();
  return true;
}

bool nsCSPParser::path(nsCSPHostSrc* aCspHost) {
  CSPPARSERLOG(("nsCSPParser::path, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  
  
  
  resetCurValue();

  if (!accept(SLASH)) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-invalid-source"_ns,
                             {{"source"_ns, mCurToken}});
    return false;
  }
  if (atEndOfPath()) {
    
    
    
    
    aCspHost->appendPath(u"/"_ns);
    return true;
  }
  
  
  if (peek(SLASH)) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-invalid-source"_ns,
                             {{"source"_ns, mCurToken}});
    return false;
  }
  return subPath(aCspHost);
}

bool nsCSPParser::subHost() {
  CSPPARSERLOG(("nsCSPParser::subHost, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  
  
  uint32_t charCounter = 0;

  while (!atEndOfPath() && !peek(COLON) && !peek(SLASH)) {
    ++charCounter;
    while (hostChar()) {
      
      ++charCounter;
    }
    if (accept(DOT) && !hostChar()) {
      return false;
    }
    if (charCounter > kSubHostPathCharacterCutoff) {
      return false;
    }
  }
  return true;
}




nsCSPHostSrc* nsCSPParser::host() {
  CSPPARSERLOG(("nsCSPParser::host, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  
  
  
  if (accept(WILDCARD)) {
    
    if (atEnd() || peek(COLON)) {
      return new nsCSPHostSrc(mCurValue);
    }
    
    if (!accept(DOT)) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-invalid-host"_ns, {{"host"_ns, mCurToken}});
      return nullptr;
    }
  }

  
  if (!hostChar()) {
    logWarningErrorToConsole(nsIScriptError::warningFlag, "csp-invalid-host"_ns,
                             {{"host"_ns, mCurToken}});
    return nullptr;
  }

  
  if (!subHost()) {
    logWarningErrorToConsole(nsIScriptError::warningFlag, "csp-invalid-host"_ns,
                             {{"host"_ns, mCurToken}});
    return nullptr;
  }

  
  if (CSP_IsQuotelessKeyword(mCurValue)) {
    nsString keyword = mCurValue;
    ToLowerCase(keyword);
    logWarningErrorToConsole(
        nsIScriptError::warningFlag, "csp-hostname-might-be-keyword"_ns,
        {{"hostname"_ns, mCurToken}, {"keyword"_ns, keyword}});
  }

  
  return new nsCSPHostSrc(mCurValue);
}










nsCSPBaseSrc* nsCSPParser::keywordSource() {
  CSPPARSERLOG(("nsCSPParser::keywordSource, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  
  if (CSP_IsKeyword(mCurToken, CSP_SELF)) {
    return CSP_CreateHostSrcFromSelfURI(mSelfURI);
  }

  if (CSP_IsKeyword(mCurToken, CSP_REPORT_SAMPLE)) {
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  
  
  
  auto warnIfNotScriptDirective = [this](const nsAString& aKeyword) {
    if (!CSP_IsDirective(mCurDir[0],
                         nsIContentSecurityPolicy::SCRIPT_SRC_DIRECTIVE) &&
        !CSP_IsDirective(mCurDir[0],
                         nsIContentSecurityPolicy::SCRIPT_SRC_ELEM_DIRECTIVE) &&
        !CSP_IsDirective(mCurDir[0],
                         nsIContentSecurityPolicy::SCRIPT_SRC_ATTR_DIRECTIVE) &&
        !CSP_IsDirective(mCurDir[0],
                         nsIContentSecurityPolicy::DEFAULT_SRC_DIRECTIVE)) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-ignoring-strict-dynamic"_ns,
                               {{"source"_ns, nsString(aKeyword)}});
    }
  };

  if (CSP_IsKeyword(mCurToken, CSP_STRICT_DYNAMIC)) {
    warnIfNotScriptDirective(u"strict-dynamic"_ns);
    mStrictDynamic = true;
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  if (StaticPrefs::security_csp_strict_dynamic_url_enabled() &&
      CSP_IsKeyword(mCurToken, CSP_STRICT_DYNAMIC_URL)) {
    warnIfNotScriptDirective(u"strict-dynamic-url"_ns);
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  if (CSP_IsKeyword(mCurToken, CSP_UNSAFE_INLINE)) {
    
    
    if (mUnsafeInlineKeywordSrc) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-ignoring-duplicate-source"_ns,
                               {{"source"_ns, mCurToken}});
      return nullptr;
    }
    
    
    mUnsafeInlineKeywordSrc =
        new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
    return mUnsafeInlineKeywordSrc;
  }

  if (CSP_IsKeyword(mCurToken, CSP_UNSAFE_EVAL)) {
    mHasAnyUnsafeEval = true;
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  if (CSP_IsKeyword(mCurToken, CSP_WASM_UNSAFE_EVAL)) {
    mHasAnyUnsafeEval = true;
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  if (CSP_IsKeyword(mCurToken, CSP_UNSAFE_HASHES)) {
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  if (CSP_IsKeyword(mCurToken, CSP_TRUSTED_TYPES_EVAL)) {
    return new nsCSPKeywordSrc(CSP_UTF16KeywordToEnum(mCurToken));
  }

  return nullptr;
}



nsCSPHostSrc* nsCSPParser::hostSource() {
  CSPPARSERLOG(("nsCSPParser::hostSource, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  nsCSPHostSrc* cspHost = host();
  if (!cspHost) {
    
    return nullptr;
  }

  
  
  
  if (peek(COLON)) {
    if (!port()) {
      delete cspHost;
      return nullptr;
    }
    cspHost->setPort(mCurValue);
  }

  if (atEndOfPath()) {
    return cspHost;
  }

  
  
  
  if (!path(cspHost)) {
    
    
    
    delete cspHost;
    return nullptr;
  }
  
  
  if (mOriginOnly) {
    cspHost->clearPath();
  }
  return cspHost;
}


nsCSPSchemeSrc* nsCSPParser::schemeSource() {
  CSPPARSERLOG(("nsCSPParser::schemeSource, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  if (!accept(isCharacterToken)) {
    return nullptr;
  }
  while (schemeChar()) { 
  }
  nsString scheme = mCurValue;

  
  if (!accept(COLON)) {
    return nullptr;
  }

  
  
  if (peek(isNumberToken) || peek(WILDCARD)) {
    return nullptr;
  }

  return new nsCSPSchemeSrc(scheme);
}


nsCSPNonceSrc* nsCSPParser::nonceSource() {
  CSPPARSERLOG(("nsCSPParser::nonceSource, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  if (!StringBeginsWith(mCurToken, kCSPNonceSourcePrefix,
                        nsASCIICaseInsensitiveStringComparator) ||
      mCurToken.Last() != SINGLEQUOTE) {
    return nullptr;
  }

  
  const nsAString& expr = Substring(mCurToken, 1, mCurToken.Length() - 2);

  int32_t dashIndex = expr.FindChar(DASH);
  if (dashIndex < 0) {
    return nullptr;
  }
  if (!isValidBase64Value(Substring(expr, dashIndex + 1))) {
    return nullptr;
  }

  
  mHasHashOrNonce = true;
  return new nsCSPNonceSrc(Substring(expr, dashIndex + 1));
}

static bool ExtractAlgorithmAndHash(const nsAString& aExpr,
                                    nsAString& aOutAlgorithm,
                                    nsAString& aOutHash) {
  int32_t dashIndex = aExpr.FindChar(DASH);
  if (dashIndex < 0) {
    return false;
  }

  const nsAString& algorithm = Substring(aExpr, 0, dashIndex);
  const nsAString& hash = Substring(aExpr, dashIndex + 1);

  if (!nsCSPParser::isValidBase64Value(hash)) {
    return false;
  }

  for (auto hashSourceValidFn : kHashSourceValidFns) {
    if (algorithm.LowerCaseEqualsASCII(hashSourceValidFn)) {
      aOutAlgorithm = algorithm;
      aOutHash = hash;
      return true;
    }
  }

  return false;
}


nsCSPHashSrc* nsCSPParser::hashSource() {
  CSPPARSERLOG(("nsCSPParser::hashSource, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  if (mCurToken.First() != SINGLEQUOTE || mCurToken.Last() != SINGLEQUOTE) {
    return nullptr;
  }

  
  const nsAString& expr = Substring(mCurToken, 1, mCurToken.Length() - 2);

  nsAutoString algorithm;
  nsAutoString hash;
  if (!ExtractAlgorithmAndHash(expr, algorithm, hash)) {
    return nullptr;
  }

  
  mHasHashOrNonce = true;

  return new nsCSPHashSrc(algorithm, hash);
}

constexpr auto kUrlHashPrefix = u"url-"_ns;






nsCSPUrlHashSrc* nsCSPParser::urlHashSource() {
  CSPPARSERLOG(("nsCSPParser::urlHashSource, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  if (!StaticPrefs::security_csp_url_hashes_enabled()) {
    return nullptr;
  }

  
  if (mCurToken.First() != SINGLEQUOTE || mCurToken.Last() != SINGLEQUOTE) {
    return nullptr;
  }

  
  const nsAString& expr = Substring(mCurToken, 1, mCurToken.Length() - 2);

  
  if (!StringBeginsWith(expr, kUrlHashPrefix,
                        nsASCIICaseInsensitiveStringComparator)) {
    return nullptr;
  }

  
  const nsAString& hashExpr = Substring(expr, kUrlHashPrefix.Length());

  nsAutoString algorithm;
  nsAutoString hash;
  if (!ExtractAlgorithmAndHash(hashExpr, algorithm, hash)) {
    return nullptr;
  }

  mHasUrlHash = true;

  return new nsCSPUrlHashSrc(algorithm, hash);
}







nsCSPBaseSrc* nsCSPParser::sourceExpression() {
  CSPPARSERLOG(("nsCSPParser::sourceExpression, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  if (nsCSPBaseSrc* cspKeyword = keywordSource()) {
    return cspKeyword;
  }

  
  if (nsCSPNonceSrc* cspNonce = nonceSource()) {
    return cspNonce;
  }

  
  if (nsCSPHashSrc* cspHash = hashSource()) {
    return cspHash;
  }

  
  if (nsCSPUrlHashSrc* cspUrlHash = urlHashSource()) {
    return cspUrlHash;
  }

  return schemeOrHostSource();
}

nsCSPBaseSrc* nsCSPParser::schemeOrHostSource() {
  
  
  
  if (mCurToken.EqualsASCII("*")) {
    return new nsCSPHostSrc(u"*"_ns);
  }

  
  
  
  
  
  resetCurChar(mCurToken);

  
  nsAutoString parsedScheme;
  if (nsCSPSchemeSrc* cspScheme = schemeSource()) {
    
    if (atEnd()) {
      return cspScheme;
    }
    
    
    
    
    cspScheme->toString(parsedScheme);
    parsedScheme.Trim(":", false, true);
    delete cspScheme;

    
    
    if (!accept(SLASH) || !accept(SLASH)) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-unrecognized-source"_ns,
                               {{"source"_ns, mCurToken}});
      return nullptr;
    }
  }

  
  
  
  resetCurValue();

  
  
  if (parsedScheme.IsEmpty()) {
    
    
    resetCurChar(mCurToken);
    nsAutoCString selfScheme;
    mSelfURI->GetScheme(selfScheme);
    parsedScheme.AssignASCII(selfScheme.get());
  }

  
  
  if (nsCSPHostSrc* cspHost = hostSource()) {
    
    cspHost->setScheme(parsedScheme);
    cspHost->setWithinFrameAncestorsDir(mParsingFrameAncestorsDir);
    return cspHost;
  }
  
  return nullptr;
}


mozilla::UniquePtr<nsCSPBaseSrc> nsCSPParser::parseSingleSourceExpression(
    const nsAString& aSourceExpression, nsIPrincipal* aPrincipal) {
  MOZ_ASSERT(aPrincipal);

  nsCOMPtr<nsIURI> selfURI = aPrincipal->GetURI();
  if (!selfURI) {
    return nullptr;
  }

  if (aSourceExpression.IsEmpty() ||
      CSP_IsInvalidDirectiveValue(aSourceExpression)) {
    return nullptr;
  }

  policyTokens tokens;
  nsCSPParser parser(tokens, selfURI, nullptr, false, true);
  parser.mCurToken = aSourceExpression;
  parser.mOriginOnly = true;

  return mozilla::UniquePtr<nsCSPBaseSrc>(parser.schemeOrHostSource());
}

void nsCSPParser::logWarningForIgnoringNoneKeywordToConsole() {
  logWarningErrorToConsole(
      nsIScriptError::warningFlag, "csp-ignoring-unknown-option"_ns,
      {{"option"_ns, nsDependentString(CSP_EnumToUTF16Keyword(CSP_NONE))}});
}









void nsCSPParser::sourceList(nsTArray<nsCSPBaseSrc*>& outSrcs) {
  bool isNone = false;

  
  for (uint32_t i = 1; i < mCurDir.Length(); i++) {
    
    
    mCurToken = mCurDir[i];
    resetCurValue();

    CSPPARSERLOG(("nsCSPParser::sourceList, mCurToken: %s, mCurValue: %s",
                  NS_ConvertUTF16toUTF8(mCurToken).get(),
                  NS_ConvertUTF16toUTF8(mCurValue).get()));

    
    
    
    
    if (CSP_IsKeyword(mCurToken, CSP_NONE)) {
      isNone = true;
      continue;
    }
    
    nsCSPBaseSrc* src = sourceExpression();
    if (src) {
      outSrcs.AppendElement(src);
    }
  }

  
  if (isNone) {
    
    if (outSrcs.IsEmpty() ||
        (outSrcs.Length() == 1 && outSrcs[0]->isReportSample())) {
      nsCSPKeywordSrc* keyword = new nsCSPKeywordSrc(CSP_NONE);
      outSrcs.InsertElementAt(0, keyword);
    }
    
    else {
      logWarningForIgnoringNoneKeywordToConsole();
    }
  }
}

void nsCSPParser::reportURIList(nsCSPDirective* aDir) {
  CSPPARSERLOG(("nsCSPParser::reportURIList"));

  nsTArray<nsCSPBaseSrc*> srcs;
  nsCOMPtr<nsIURI> uri;
  nsresult rv;

  
  for (uint32_t i = 1; i < mCurDir.Length(); i++) {
    mCurToken = mCurDir[i];

    CSPPARSERLOG(("nsCSPParser::reportURIList, mCurToken: %s, mCurValue: %s",
                  NS_ConvertUTF16toUTF8(mCurToken).get(),
                  NS_ConvertUTF16toUTF8(mCurValue).get()));

    rv = NS_NewURI(getter_AddRefs(uri), mCurToken, "", mSelfURI);

    
    if (NS_FAILED(rv)) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-report-uri-parse-error"_ns,
                               {{"uri"_ns, mCurToken}});
      continue;
    }

    
    nsCSPReportURI* reportURI = new nsCSPReportURI(uri);
    srcs.AppendElement(reportURI);
  }

  if (srcs.Length() == 0) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-ignoring-directive-without-values"_ns,
                             {{"directive"_ns, mCurToken}});
    delete aDir;
    return;
  }

  aDir->addSrcs(srcs);
  mPolicy->addDirective(aDir);
}

void nsCSPParser::reportGroup(nsCSPDirective* aDir) {
  CSPPARSERLOG(("nsCSPParser::reportGroup"));

  if (mCurDir.Length() < 2) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-ignoring-directive-without-values"_ns,
                             {{"directive"_ns, mCurToken}});
    delete aDir;
    return;
  }

  nsTArray<nsCSPBaseSrc*> srcs;
  mCurToken = mCurDir[1];

  CSPPARSERLOG(("nsCSPParser::reportGroup, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  resetCurChar(mCurToken);
  while (!atEnd()) {
    if (isGroupDelim(*mCurChar) ||
        nsContentUtils::IsHTMLWhitespace(*mCurChar)) {
      nsString badChar(mozilla::Span(mCurChar, 1));
      logWarningErrorToConsole(
          nsIScriptError::warningFlag, "csp-ignoring-invalid-report-group"_ns,
          {{"group"_ns, mCurToken}, {"character"_ns, badChar}});
      delete aDir;
      return;
    }
    advance();
  }

  nsCSPGroup* group = new nsCSPGroup(mCurToken);
  srcs.AppendElement(group);
  aDir->addSrcs(srcs);
  mPolicy->addDirective(aDir);
  aDir = nullptr;
};





void nsCSPParser::sandboxFlagList(nsCSPDirective* aDir) {
  CSPPARSERLOG(("nsCSPParser::sandboxFlagList"));

  nsAutoString flags;

  
  for (uint32_t i = 1; i < mCurDir.Length(); i++) {
    mCurToken = mCurDir[i];

    CSPPARSERLOG(("nsCSPParser::sandboxFlagList, mCurToken: %s, mCurValue: %s",
                  NS_ConvertUTF16toUTF8(mCurToken).get(),
                  NS_ConvertUTF16toUTF8(mCurValue).get()));

    if (!nsContentUtils::IsValidSandboxFlag(mCurToken)) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-invalid-sandbox-flag"_ns,
                               {{"flag"_ns, mCurToken}});
      continue;
    }

    flags.Append(mCurToken);
    if (i != mCurDir.Length() - 1) {
      flags.AppendLiteral(" ");
    }
  }

  
  
  nsTArray<nsCSPBaseSrc*> srcs;
  srcs.AppendElement(new nsCSPSandboxFlags(flags));
  aDir->addSrcs(srcs);
  mPolicy->addDirective(aDir);
}

static bool IsValidRequireTrustedTypesForDirectiveValue(
    const nsAString& aToken) {
  return aToken.Equals(kValidRequireTrustedTypesForDirectiveValue);
}

void nsCSPParser::handleRequireTrustedTypesForDirective(nsCSPDirective* aDir) {
  CSPPARSERLOG(("nsCSPParser::handleTrustedTypesDirective"));

  
  
  
  
  
  
  
  
  if (mCurDir.Length() < 2) {
    nsString numberOfTokensStr;

    
    numberOfTokensStr.AppendInt(static_cast<uint64_t>(mCurDir.Length()));

    logWarningErrorToConsole(nsIScriptError::errorFlag,
                             "csp-invalid-require-trusted-types-for-count"_ns,
                             {{"count"_ns, numberOfTokensStr}});
    delete aDir;
    return;
  }

  nsTArray<nsCSPBaseSrc*> trustedTypesSinkGroupKeywords;
  bool foundValidTrustedTypesSinkGroupKeyword = false;
  for (uint32_t i = 1; i < mCurDir.Length(); ++i) {
    mCurToken = mCurDir[i];

    CSPPARSERLOG(
        ("nsCSPParser::handleRequireTrustedTypesForDirective, mCurToken: %s",
         NS_ConvertUTF16toUTF8(mCurToken).get()));

    if (!IsValidRequireTrustedTypesForDirectiveValue(mCurToken)) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-invalid-require-trusted-types-for-value"_ns,
                               {{"token"_ns, mCurToken}});
    } else {
      foundValidTrustedTypesSinkGroupKeyword = true;
    }
    trustedTypesSinkGroupKeywords.AppendElement(
        new nsCSPRequireTrustedTypesForDirectiveValue(mCurToken));
  }
  if (!foundValidTrustedTypesSinkGroupKeyword) {
    for (auto* trustedTypesSinkGroupKeyword : trustedTypesSinkGroupKeywords) {
      delete trustedTypesSinkGroupKeyword;
    }
    delete aDir;
    return;
  }
  aDir->addSrcs(trustedTypesSinkGroupKeywords);
  mPolicy->addDirective(aDir);
}


static bool IsValidTrustedTypesWildcard(const nsAString& aToken) {
  
  return aToken.Length() == 1 && aToken.First() == WILDCARD;
}

static bool IsValidTrustedTypesPolicyNameChar(char16_t aChar) {
  
  
  return nsContentUtils::IsAlphanumeric(aChar) || aChar == DASH ||
         aChar == NUMBER_SIGN || aChar == EQUALS || aChar == UNDERLINE ||
         aChar == SLASH || aChar == ATSYMBOL || aChar == DOT ||
         aChar == PERCENT_SIGN;
}


static bool IsValidTrustedTypesPolicyName(const nsAString& aToken) {
  
  

  if (aToken.IsEmpty()) {
    return false;
  }

  for (uint32_t i = 0; i < aToken.Length(); ++i) {
    if (!IsValidTrustedTypesPolicyNameChar(aToken.CharAt(i))) {
      return false;
    }
  }

  return true;
}

void nsCSPParser::handleTrustedTypesDirective(nsCSPDirective* aDir) {
  CSPPARSERLOG(("nsCSPParser::handleTrustedTypesDirective"));

  nsTArray<nsCSPBaseSrc*> trustedTypesExpressions;

  bool containsKeywordNone = false;

  
  
  for (uint32_t i = 1; i < mCurDir.Length(); ++i) {
    mCurToken = mCurDir[i];

    CSPPARSERLOG(("nsCSPParser::handleTrustedTypesDirective, mCurToken: %s",
                  NS_ConvertUTF16toUTF8(mCurToken).get()));

    
    if (IsValidTrustedTypesPolicyName(mCurToken)) {
      trustedTypesExpressions.AppendElement(
          new nsCSPTrustedTypesDirectivePolicyName(mCurToken));
    } else if (CSP_IsKeyword(mCurToken, CSP_NONE)) {
      containsKeywordNone = true;
    } else if (CSP_IsKeyword(mCurToken, CSP_ALLOW_DUPLICATES)) {
      trustedTypesExpressions.AppendElement(
          new nsCSPKeywordSrc(CSP_ALLOW_DUPLICATES));
    } else if (IsValidTrustedTypesWildcard(mCurToken)) {
      trustedTypesExpressions.AppendElement(
          new nsCSPTrustedTypesDirectivePolicyName(mCurToken));
    } else {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-invalid-trusted-types-expression"_ns,
                               {{"token"_ns, mCurToken}});
      trustedTypesExpressions.AppendElement(
          new nsCSPTrustedTypesDirectiveInvalidToken(mCurToken));
    }
  }

  if (trustedTypesExpressions.IsEmpty()) {
    
    
    trustedTypesExpressions.AppendElement(new nsCSPKeywordSrc(CSP_NONE));
  } else if (containsKeywordNone) {
    
    
    logWarningForIgnoringNoneKeywordToConsole();
  }

  aDir->addSrcs(trustedTypesExpressions);
  mPolicy->addDirective(aDir);
}


void nsCSPParser::directiveValue(nsTArray<nsCSPBaseSrc*>& outSrcs) {
  CSPPARSERLOG(("nsCSPParser::directiveValue"));

  
  sourceList(outSrcs);
}


nsCSPDirective* nsCSPParser::directiveName() {
  CSPPARSERLOG(("nsCSPParser::directiveName, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  
  CSPDirective directive = CSP_StringToCSPDirective(mCurToken);
  if (directive == nsIContentSecurityPolicy::NO_DIRECTIVE) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-unknown-directive"_ns,
                             {{"directive"_ns, mCurToken}});
    return nullptr;
  }

  
  
  
  
  if (directive == nsIContentSecurityPolicy::REFLECTED_XSS_DIRECTIVE) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-unsupported-directive"_ns,
                             {{"directive"_ns, mCurToken}});
    return nullptr;
  }

  
  
  if (mPolicy->hasDirective(directive)) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-duplicate-directive"_ns,
                             {{"directive"_ns, mCurToken}});
    return nullptr;
  }

  
  
  
  if (mDeliveredViaMetaTag &&
      ((directive == nsIContentSecurityPolicy::REPORT_URI_DIRECTIVE) ||
       (directive == nsIContentSecurityPolicy::FRAME_ANCESTORS_DIRECTIVE) ||
       (directive == nsIContentSecurityPolicy::SANDBOX_DIRECTIVE))) {
    
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-ignoring-directive-from-meta"_ns,
                             {{"directive"_ns, mCurToken}});
    return nullptr;
  }

  
  if (directive == nsIContentSecurityPolicy::BLOCK_ALL_MIXED_CONTENT) {
    
    
    if (mozilla::StaticPrefs::
            security_mixed_content_upgrade_display_content()) {
      
      
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-obsolete-block-all-mixed-content"_ns,
                               {{"directive"_ns, mCurToken}});
    }
    return new nsBlockAllMixedContentDirective(directive);
  }

  
  if (directive == nsIContentSecurityPolicy::UPGRADE_IF_INSECURE_DIRECTIVE) {
    return new nsUpgradeInsecureDirective(directive);
  }

  
  
  
  if (directive == nsIContentSecurityPolicy::CHILD_SRC_DIRECTIVE) {
    mChildSrc = new nsCSPChildSrcDirective(directive);
    return mChildSrc;
  }

  
  if (directive == nsIContentSecurityPolicy::FRAME_SRC_DIRECTIVE) {
    mFrameSrc = new nsCSPDirective(directive);
    return mFrameSrc;
  }

  
  if (directive == nsIContentSecurityPolicy::WORKER_SRC_DIRECTIVE) {
    mWorkerSrc = new nsCSPDirective(directive);
    return mWorkerSrc;
  }

  
  
  
  if (directive == nsIContentSecurityPolicy::SCRIPT_SRC_DIRECTIVE) {
    mScriptSrc = new nsCSPScriptSrcDirective(directive);
    return mScriptSrc;
  }

  
  
  if (directive == nsIContentSecurityPolicy::STYLE_SRC_DIRECTIVE) {
    mStyleSrc = new nsCSPStyleSrcDirective(directive);
    return mStyleSrc;
  }

  return new nsCSPDirective(directive);
}


void nsCSPParser::directive() {
  
  
  if (mCurDir.Length() == 0) {
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-unrecognized-source"_ns,
                             {{"source"_ns, u"directive missing"_ns}});
    return;
  }

  
  
  mCurToken = mCurDir[0];

  CSPPARSERLOG(("nsCSPParser::directive, mCurToken: %s, mCurValue: %s",
                NS_ConvertUTF16toUTF8(mCurToken).get(),
                NS_ConvertUTF16toUTF8(mCurValue).get()));

  if (CSP_IsEmptyDirective(mCurValue, mCurToken)) {
    return;
  }

  
  nsCSPDirective* cspDir = directiveName();
  if (!cspDir) {
    
    
    return;
  }

  
  
  if (cspDir->equals(nsIContentSecurityPolicy::BLOCK_ALL_MIXED_CONTENT)) {
    if (mCurDir.Length() > 1) {
      logWarningErrorToConsole(
          nsIScriptError::warningFlag, "csp-ignoring-sources-for-directive"_ns,
          {{"directive"_ns, u"block-all-mixed-content"_ns}});
    }
    
    mPolicy->addDirective(cspDir);
    return;
  }

  
  
  if (cspDir->equals(nsIContentSecurityPolicy::UPGRADE_IF_INSECURE_DIRECTIVE)) {
    if (mCurDir.Length() > 1) {
      logWarningErrorToConsole(
          nsIScriptError::warningFlag, "csp-ignoring-sources-for-directive"_ns,
          {{"directive"_ns, u"upgrade-insecure-requests"_ns}});
    }
    
    mPolicy->addDirective(cspDir);
    return;
  }

  
  
  if (CSP_IsDirective(mCurDir[0],
                      nsIContentSecurityPolicy::REPORT_URI_DIRECTIVE)) {
    reportURIList(cspDir);
    return;
  }

  
  
  if (CSP_IsDirective(mCurDir[0],
                      nsIContentSecurityPolicy::REPORT_TO_DIRECTIVE)) {
    reportGroup(cspDir);
    return;
  }

  
  
  if (CSP_IsDirective(mCurDir[0],
                      nsIContentSecurityPolicy::SANDBOX_DIRECTIVE)) {
    sandboxFlagList(cspDir);
    return;
  }

  
  if (CSP_IsDirective(
          mCurDir[0],
          nsIContentSecurityPolicy::REQUIRE_TRUSTED_TYPES_FOR_DIRECTIVE)) {
    handleRequireTrustedTypesForDirective(cspDir);
    return;
  }

  if (cspDir->equals(nsIContentSecurityPolicy::TRUSTED_TYPES_DIRECTIVE)) {
    handleTrustedTypesDirective(cspDir);
    return;
  }

  
  
  mHasHashOrNonce = false;
  mHasUrlHash = false;
  mHasAnyUnsafeEval = false;
  mStrictDynamic = false;
  mUnsafeInlineKeywordSrc = nullptr;

  mParsingFrameAncestorsDir = CSP_IsDirective(
      mCurDir[0], nsIContentSecurityPolicy::FRAME_ANCESTORS_DIRECTIVE);

  
  nsTArray<nsCSPBaseSrc*> srcs;
  directiveValue(srcs);

  
  
  if (srcs.IsEmpty() || (srcs.Length() == 1 && srcs[0]->isReportSample())) {
    nsCSPKeywordSrc* keyword = new nsCSPKeywordSrc(CSP_NONE);
    srcs.InsertElementAt(0, keyword);
  }

  MaybeWarnAboutIgnoredSources(srcs);
  MaybeWarnAboutUnsafeInline(*cspDir);
  MaybeWarnAboutUnsafeEval(*cspDir);

  
  
  cspDir->addSrcs(srcs);
  mPolicy->addDirective(cspDir);
}

void nsCSPParser::MaybeWarnAboutIgnoredSources(
    const nsTArray<nsCSPBaseSrc*>& aSrcs) {
  
  if (mStrictDynamic &&
      !CSP_IsDirective(mCurDir[0],
                       nsIContentSecurityPolicy::DEFAULT_SRC_DIRECTIVE)) {
    for (uint32_t i = 0; i < aSrcs.Length(); i++) {
      nsAutoString srcStr;
      aSrcs[i]->toString(srcStr);
      
      
      
      if (!aSrcs[i]->isKeyword(CSP_STRICT_DYNAMIC) &&
          !aSrcs[i]->isKeyword(CSP_TRUSTED_TYPES_EVAL) &&
          !aSrcs[i]->isKeyword(CSP_UNSAFE_EVAL) &&
          !aSrcs[i]->isKeyword(CSP_WASM_UNSAFE_EVAL) &&
          !aSrcs[i]->isKeyword(CSP_UNSAFE_HASHES) && !aSrcs[i]->isNonce() &&
          !aSrcs[i]->isHash() && !aSrcs[i]->isUrlHash()) {
        logWarningErrorToConsole(
            nsIScriptError::warningFlag,
            "csp-ignoring-source-with-strict-dynamic"_ns,
            {{"source"_ns, srcStr}, {"directive"_ns, mCurDir[0]}});
      }
    }

    
    
    if (!mHasHashOrNonce && !mHasUrlHash) {
      logWarningErrorToConsole(nsIScriptError::warningFlag,
                               "csp-strict-dynamic-without-hash-or-nonce"_ns,
                               {{"directive"_ns, mCurDir[0]}});
    }
  }
}

void nsCSPParser::MaybeWarnAboutUnsafeInline(const nsCSPDirective& aDirective) {
  
  
  
  if (mHasHashOrNonce && mUnsafeInlineKeywordSrc &&
      (aDirective.isDefaultDirective() ||
       aDirective.equals(nsIContentSecurityPolicy::SCRIPT_SRC_DIRECTIVE) ||
       aDirective.equals(nsIContentSecurityPolicy::SCRIPT_SRC_ELEM_DIRECTIVE) ||
       aDirective.equals(nsIContentSecurityPolicy::SCRIPT_SRC_ATTR_DIRECTIVE) ||
       aDirective.equals(nsIContentSecurityPolicy::STYLE_SRC_DIRECTIVE) ||
       aDirective.equals(nsIContentSecurityPolicy::STYLE_SRC_ELEM_DIRECTIVE) ||
       aDirective.equals(nsIContentSecurityPolicy::STYLE_SRC_ATTR_DIRECTIVE))) {
    
    logWarningErrorToConsole(
        nsIScriptError::warningFlag,
        "csp-ignoring-source-with-nonce-or-hash"_ns,
        {{"source"_ns, u"'unsafe-inline'"_ns}, {"directive"_ns, mCurDir[0]}});
  }
}

void nsCSPParser::MaybeWarnAboutUnsafeEval(const nsCSPDirective& aDirective) {
  if (mHasAnyUnsafeEval &&
      (aDirective.equals(nsIContentSecurityPolicy::SCRIPT_SRC_ELEM_DIRECTIVE) ||
       aDirective.equals(
           nsIContentSecurityPolicy::SCRIPT_SRC_ATTR_DIRECTIVE))) {
    
    logWarningErrorToConsole(nsIScriptError::warningFlag,
                             "csp-ignoring-unsafe-eval"_ns,
                             {{"directive"_ns, mCurDir[0]}});
  }
}


nsCSPPolicy* nsCSPParser::policy() {
  CSPPARSERLOG(("nsCSPParser::policy"));

  mPolicy = new nsCSPPolicy();
  for (uint32_t i = 0; i < mTokens.Length(); i++) {
    
    
    
    
    
    
    bool isValid = true;
    for (const auto& token : mTokens[i]) {
      if (CSP_IsInvalidDirectiveValue(token)) {
        logWarningErrorToConsole(
            nsIScriptError::warningFlag, "csp-ignoring-invalid-token"_ns,
            {{"directive"_ns, mTokens[i][0]}, {"token"_ns, token}});
        isValid = false;
        break;
      }
    }
    if (!isValid) {
      continue;
    }

    
    
    
    mCurDir = mTokens[i].Clone();
    directive();
  }

  if (mChildSrc) {
    if (!mFrameSrc) {
      
      
      
      mChildSrc->setRestrictFrames();
    }
    if (!mWorkerSrc) {
      
      
      
      mChildSrc->setRestrictWorkers();
    }
  }

  
  
  if (mScriptSrc && !mWorkerSrc && !mChildSrc) {
    mScriptSrc->setRestrictWorkers();
  }

  
  
  if (mScriptSrc && !mPolicy->hasDirective(
                        nsIContentSecurityPolicy::SCRIPT_SRC_ELEM_DIRECTIVE)) {
    mScriptSrc->setRestrictScriptElem();
  }

  
  
  if (mScriptSrc && !mPolicy->hasDirective(
                        nsIContentSecurityPolicy::SCRIPT_SRC_ATTR_DIRECTIVE)) {
    mScriptSrc->setRestrictScriptAttr();
  }

  
  
  if (mStyleSrc && !mPolicy->hasDirective(
                       nsIContentSecurityPolicy::STYLE_SRC_ELEM_DIRECTIVE)) {
    mStyleSrc->setRestrictStyleElem();
  }

  
  
  if (mStyleSrc && !mPolicy->hasDirective(
                       nsIContentSecurityPolicy::STYLE_SRC_ATTR_DIRECTIVE)) {
    mStyleSrc->setRestrictStyleAttr();
  }

  return mPolicy;
}

nsCSPPolicy* nsCSPParser::parseContentSecurityPolicy(
    const nsAString& aPolicyString, nsIURI* aSelfURI, bool aReportOnly,
    nsCSPContext* aCSPContext, bool aDeliveredViaMetaTag,
    bool aSuppressLogMessages) {
  if (CSPPARSERLOGENABLED()) {
    CSPPARSERLOG(("nsCSPParser::parseContentSecurityPolicy, policy: %s",
                  NS_ConvertUTF16toUTF8(aPolicyString).get()));
    CSPPARSERLOG(("nsCSPParser::parseContentSecurityPolicy, selfURI: %s",
                  aSelfURI->GetSpecOrDefault().get()));
    CSPPARSERLOG(("nsCSPParser::parseContentSecurityPolicy, reportOnly: %s",
                  (aReportOnly ? "true" : "false")));
    CSPPARSERLOG(
        ("nsCSPParser::parseContentSecurityPolicy, deliveredViaMetaTag: %s",
         (aDeliveredViaMetaTag ? "true" : "false")));
  }

  NS_ASSERTION(aSelfURI, "Can not parseContentSecurityPolicy without aSelfURI");

  
  
  
  

  nsTArray<CopyableTArray<nsString> > tokens;
  PolicyTokenizer::tokenizePolicy(aPolicyString, tokens);

  nsCSPParser parser(tokens, aSelfURI, aCSPContext, aDeliveredViaMetaTag,
                     aSuppressLogMessages);

  
  nsCSPPolicy* policy = parser.policy();

  
  if (aReportOnly) {
    policy->setReportOnlyFlag(true);
    if (!policy->hasDirective(nsIContentSecurityPolicy::REPORT_TO_DIRECTIVE) &&
        !policy->hasDirective(nsIContentSecurityPolicy::REPORT_URI_DIRECTIVE) &&
        !CSP_IsBrowserXHTML(aSelfURI)) {
      nsAutoCString prePath;
      nsresult rv = aSelfURI->GetPrePath(prePath);
      NS_ENSURE_SUCCESS(rv, policy);
      parser.logWarningErrorToConsole(nsIScriptError::warningFlag,
                                      "csp-report-only-without-reporting"_ns,
                                      {{"origin"_ns, prePath}});
    }
  }

  policy->setDeliveredViaMetaTagFlag(aDeliveredViaMetaTag);

  if (policy->getNumDirectives() == 0) {
    
    
    delete policy;
    return nullptr;
  }

  if (CSPPARSERLOGENABLED()) {
    nsString parsedPolicy;
    policy->toString(parsedPolicy);
    CSPPARSERLOG(("nsCSPParser::parseContentSecurityPolicy, parsedPolicy: %s",
                  NS_ConvertUTF16toUTF8(parsedPolicy).get()));
  }

  return policy;
}
