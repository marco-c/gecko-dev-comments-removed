



#define NS_HTML5_TREE_BUILDER_HANDLE_ARRAY_LENGTH 512
private:
using Encoding = mozilla::Encoding;
template <typename T>
using NotNull = mozilla::NotNull<T>;

nsHtml5OplessBuilder* mBuilder;





class SanitizerState;
mozilla::UniquePtr<SanitizerState> mSanitizerState;



class BorrowableText {
 public:
  void Start(char16_t* aStart, char16_t* aEnd) {
    MOZ_ASSERT(!mBorrowed);
    mStart = aStart;
    mEnd = aEnd;
  }

  void Stop() { *this = BorrowableText(); }

  
  bool TryBorrow(const char16_t* aSrc, int32_t aLength) {
    std::less<const char16_t*> less;
    if (less(aSrc, mStart) || less(mEnd, aSrc + aLength)) {
      return false;
    }
    MOZ_ASSERT(!mBorrowed);
    mBorrowed = mStart + (aSrc - mStart);
    return true;
  }

  
  
  bool IsBorrowed() const { return mBorrowed; }

  
  char16_t* Take() { return std::exchange(mBorrowed, nullptr); }

 private:
  char16_t* mStart = nullptr;
  char16_t* mEnd = nullptr;
  char16_t* mBorrowed = nullptr;
};
BorrowableText mBorrowableText;





nsHtml5Highlighter* mViewSource;
mozilla::ImportScanner mImportScanner;
nsTArray<nsHtml5TreeOperation> mOpQueue;
nsTArray<nsHtml5SpeculativeLoad> mSpeculativeLoadQueue;
nsAHtml5TreeOpSink* mOpSink;
mozilla::UniquePtr<nsIContent*[]> mHandles;
int32_t mHandlesUsed;
nsTArray<mozilla::UniquePtr<nsIContent*[]>> mOldHandles;
nsHtml5TreeOpStage* mSpeculativeLoadStage;
nsresult mBroken;











bool mCurrentHtmlScriptCannotDocumentWriteOrBlock;
bool mPreventScriptExecution;








bool mGenerateSpeculativeLoads;

bool mHasSeenImportMap;







mozilla::Maybe<RefPtr<mozilla::dom::CustomElementRegistry>>
    mCustomElementRegistry;

#ifdef DEBUG
bool mActive;
#endif





void documentMode(nsHtml5DocumentMode m);

nsIContentHandle* getDocumentFragmentForTemplate(nsIContentHandle* aTemplate);
void setDocumentFragmentForTemplate(nsIContentHandle* aTemplate,
                                    nsIContentHandle* aFragment);

nsIContentHandle* getShadowRootFromHost(
    nsIContentHandle* aHost, nsIContentHandle* aTemplateNode,
    nsHtml5String aShadowRootMode, bool aShadowRootIsClonable,
    bool aShadowRootIsSerializable, bool aShadowRootDelegatesFocus,
    bool aShadowRootCustomElementRegistry,
    nsHtml5String aShadowRootSlotAssignment,
    nsHtml5String aShadowRootReferenceTarget);

nsIContentHandle* getFormPointerForContext(nsIContentHandle* aContext);
























nsIContentHandle* AllocateContentHandle();


MOZ_NEVER_INLINE nsIContentHandle* createElementWithoutBuilder(
    int32_t aNamespace, nsAtom* aName, nsHtml5HtmlAttributes* aAttributes,
    nsIContentHandle* aIntendedParent, nsHtml5ContentCreatorFunction aCreator);


MOZ_NEVER_INLINE void CopyBorrowedText();


void AppendToCharBuffer(const char16_t* aSrc, int32_t aLength);


void accumulateCharactersForced(const char16_t* aBuf, int32_t aStart,
                                int32_t aLength);

void MarkAsBrokenAndRequestSuspensionWithBuilder(nsresult aRv) {
  mBuilder->MarkAsBroken(aRv);
  requestSuspension();
}

void MarkAsBrokenAndRequestSuspensionWithoutBuilder(nsresult aRv) {
  MarkAsBroken(aRv);
  requestSuspension();
}

void MarkAsBrokenFromPortability(nsresult aRv);

public:
explicit nsHtml5TreeBuilder(nsHtml5OplessBuilder* aBuilder);

nsHtml5TreeBuilder(nsAHtml5TreeOpSink* aOpSink, nsHtml5TreeOpStage* aStage,
                   bool aGenerateSpeculativeLoads);

~nsHtml5TreeBuilder();

bool WantsLineAndColumn() {
  
  
  
  
  
  return !(mBuilder && mPreventScriptExecution);
}

void StartPlainTextViewSource(const nsAutoString& aTitle);

void StartPlainText();

void StartPlainTextBody();

bool HasScriptThatMayDocumentWriteOrBlock();

void SetOpSink(nsAHtml5TreeOpSink* aOpSink) { mOpSink = aOpSink; }

void ClearOps() { mOpQueue.Clear(); }






mozilla::Result<bool, nsresult> Flush(bool aDiscretionary = false);

void FlushLoads();








void SetDocumentCharset(NotNull<const Encoding*> aEncoding,
                        nsCharsetSource aCharsetSource,
                        bool aCommitEncodingSpeculation);




void UpdateCharsetSource(nsCharsetSource aCharsetSource);

void StreamEnded();

void NeedsCharsetSwitchTo(NotNull<const Encoding*> aEncoding, int32_t aSource,
                          int32_t aLineNumber);

void MaybeComplainAboutCharset(const char* aMsgId, bool aError,
                               int32_t aLineNumber);

void TryToEnableEncodingMenu();

void AddSnapshotToScript(nsAHtml5TreeBuilderState* aSnapshot, int32_t aLine);

void DropHandles();

void SetPreventScriptExecution(bool aPrevent) {
  mPreventScriptExecution = aPrevent;
}

void SetCustomElementRegistry(
    mozilla::Maybe<RefPtr<mozilla::dom::CustomElementRegistry>> aRegistry) {
  mCustomElementRegistry = std::move(aRegistry);
}







void SetSanitizer(mozilla::dom::Sanitizer* aSanitizer, bool aSafe);







bool sanitizerRedirectsClone(nsIContentHandle* aClone) {
  return MOZ_UNLIKELY(mSanitizerState) &&
         SanitizerRedirectsCloneImpl(static_cast<nsIContent*>(aClone));
}






void sanitizerDeferRedirect(nsIContentHandle* aFurthestBlock) {
  if (MOZ_UNLIKELY(mSanitizerState)) {
    SanitizerDeferRedirectImpl(static_cast<nsIContent*>(aFurthestBlock));
  }
}







void sanitizerRedirectPending(nsIContentHandle* aParent) {
  if (MOZ_UNLIKELY(mSanitizerState)) {
    SanitizerRedirectPendingImpl(static_cast<nsIContent*>(aParent));
  }
}

void sanitizerRedirectPendingToFosterParent(nsIContentHandle* aTable,
                                            nsIContentHandle* aStackParent) {
  if (MOZ_UNLIKELY(mSanitizerState)) {
    SanitizerRedirectPendingToFosterParentImpl(
        static_cast<nsIContent*>(aTable),
        static_cast<nsIContent*>(aStackParent));
  }
}







void sanitizerRedirectBelowFormattingClone(int32_t aClonePos) {
  if (MOZ_UNLIKELY(mSanitizerState)) {
    SanitizerRedirectBelowFormattingCloneImpl(aClonePos);
  }
}








bool sanitizerDropsTemplateToken(nsHtml5HtmlAttributes* aAttributes) {
  return MOZ_UNLIKELY(mSanitizerState) &&
         SanitizerDropsTemplateTokenImpl(aAttributes);
}




MOZ_NEVER_INLINE bool SanitizerRedirectsCloneImpl(nsIContent* aClone);
MOZ_NEVER_INLINE void SanitizerDeferRedirectImpl(nsIContent* aFurthestBlock);
MOZ_NEVER_INLINE void SanitizerRedirectPendingImpl(nsIContent* aParent);
MOZ_NEVER_INLINE void SanitizerRedirectPendingToFosterParentImpl(
    nsIContent* aTable, nsIContent* aStackParent);
MOZ_NEVER_INLINE void SanitizerRedirectBelowFormattingCloneImpl(
    int32_t aClonePos);
MOZ_NEVER_INLINE bool SanitizerDropsTemplateTokenImpl(
    nsHtml5HtmlAttributes* aAttributes);
MOZ_NEVER_INLINE void SanitizedAppendElement(nsIContent* aChild,
                                             nsIContent* aParent);
MOZ_NEVER_INLINE void SanitizedAppendCharacters(nsIContent* aParent,
                                                char16_t* aBuffer,
                                                int32_t aLength);
MOZ_NEVER_INLINE void SanitizedAppendComment(nsIContent* aParent,
                                             char16_t* aBuffer,
                                             int32_t aLength);
MOZ_NEVER_INLINE void SanitizedFosterParentCharacters(char16_t* aBuffer,
                                                      int32_t aLength,
                                                      nsIContent* aTable,
                                                      nsIContent* aStackParent);
MOZ_NEVER_INLINE void SanitizedFosterParentChild(nsIContent* aChild,
                                                 nsIContent* aTable,
                                                 nsIContent* aStackParent);

bool HasBuilder() { return mBuilder; }






void StartBorrowingText(char16_t* aStart, char16_t* aEnd) {
  MOZ_ASSERT(mBuilder);
  mBorrowableText.Start(aStart, aEnd);
}

void StopBorrowingText() { mBorrowableText.Stop(); }



bool HasSanitizer() { return !!mSanitizerState; }









bool EnsureBufferSpace(int32_t aLength);

void EnableViewSource(nsHtml5Highlighter* aHighlighter);

void errDeepTree();

void errStrayStartTag(nsAtom* aName);

void errStrayEndTag(nsAtom* aName);

void errUnclosedElements(int32_t aIndex, nsAtom* aName);

void errUnclosedElementsImplied(int32_t aIndex, nsAtom* aName);

void errUnclosedElementsCell(int32_t aIndex);

void errStrayDoctype();

void errAlmostStandardsDoctype();

void errQuirkyDoctype();

void errNonSpaceInTrailer();

void errNonSpaceAfterFrameset();

void errNonSpaceInFrameset();

void errNonSpaceAfterBody();

void errNonSpaceInColgroupInFragment();

void errNonSpaceInNoscriptInHead();

void errFooBetweenHeadAndBody(nsAtom* aName);

void errStartTagWithoutDoctype();

void errNoSelectInTableScope();

void errStartSelectWhereEndSelectExpected();

void errStartTagWithSelectOpen(nsAtom* aName);

void errBadStartTagInNoscriptInHead(nsAtom* aName);

void errImage();

void errIsindex();

void errFooSeenWhenFooOpen(nsAtom* aName);

void errHeadingWhenHeadingOpen();

void errFramesetStart();

void errNoCellToClose();

void errStartTagInTable(nsAtom* aName);

void errFormWhenFormOpen();

void errTableSeenWhileTableOpen();

void errStartTagInTableBody(nsAtom* aName);

void errEndTagSeenWithoutDoctype();

void errEndTagAfterBody();

void errEndTagSeenWithSelectOpen(nsAtom* aName);

void errGarbageInColgroup();

void errEndTagBr();

void errNoElementToCloseButEndTagSeen(nsAtom* aName);

void errHtmlStartTagInForeignContext(nsAtom* aName);

void errNoTableRowToClose();

void errNonSpaceInTable();

void errUnclosedChildrenInRuby();

void errStartTagSeenWithoutRuby(nsAtom* aName);

void errSelfClosing();

void errNoCheckUnclosedElementsOnStack();

void errEndTagDidNotMatchCurrentOpenElement(nsAtom* aName, nsAtom* aOther);

void errEndTagViolatesNestingRules(nsAtom* aName);

void errEndWithUnclosedElements(nsAtom* aName);

void errListUnclosedStartTags(int32_t aIgnored);

void MarkAsBroken(nsresult aRv);





nsresult IsBroken() { return mBroken; }






bool AllowsCharacterWriteThrough() {
  switch (mode) {
    case IN_BODY:
    case IN_CELL:
    case IN_CAPTION:
    case TEXT:
    case IN_TABLE:
    case IN_TABLE_BODY:
    case IN_ROW:
      return true;
    default:
      return false;
  }
}





bool DropLeadingLineFeedForWriteThrough(char16_t aFirst) {
  if (needToDropLF && aFirst == '\n') {
    needToDropLF = false;
    return true;
  }
  return false;
}





char16_t* CharBufferWriteThroughSpace(int32_t& aAvailable) {
  aAvailable = charBuffer.length - charBufferLen;
  return charBuffer + charBufferLen;
}





void CommitCharBufferWriteThrough(int32_t aLength) {
  MOZ_ASSERT(aLength > 0);
  MOZ_ASSERT(AllowsCharacterWriteThrough());
  MOZ_ASSERT(charBufferLen + aLength <= charBuffer.length);
  needToDropLF = false;
  if ((mode == IN_BODY || mode == IN_CELL || mode == IN_CAPTION) &&
      !isInForeignButNotHtmlOrMathTextIntegrationPoint()) {
    reconstructTheActiveFormattingElements();
  }
  charBufferLen += aLength;
}
