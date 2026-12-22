



#include "IMEContentObserver.h"

#include <algorithm>

#include "ContentEventHandler.h"
#include "WritingModes.h"
#include "mozilla/Assertions.h"
#include "mozilla/AsyncEventDispatcher.h"
#include "mozilla/AutoRestore.h"
#include "mozilla/ErrorResult.h"
#include "mozilla/EventStateManager.h"
#include "mozilla/IMEStateManager.h"
#include "mozilla/Logging.h"
#include "mozilla/MouseEvents.h"
#include "mozilla/PresShell.h"
#include "mozilla/StaticPrefs_intl.h"
#include "mozilla/StaticPrefs_test.h"
#include "mozilla/TextComposition.h"
#include "mozilla/TextControlElement.h"
#include "mozilla/TextControlState.h"
#include "mozilla/TextEvents.h"
#include "mozilla/dom/AncestorIterator.h"
#include "mozilla/dom/Document.h"
#include "mozilla/dom/EditContext.h"
#include "mozilla/dom/Element.h"
#include "mozilla/dom/Range.h"
#include "mozilla/dom/Selection.h"
#include "nsAtom.h"
#include "nsContentUtils.h"
#include "nsDocShell.h"
#include "nsElementTable.h"
#include "nsIContent.h"
#include "nsIFrame.h"
#include "nsINode.h"
#include "nsISelectionController.h"
#include "nsISupports.h"
#include "nsIWeakReferenceUtils.h"
#include "nsIWidget.h"
#include "nsPresContext.h"
#include "nsRefreshDriver.h"
#include "nsString.h"

namespace mozilla {

using RawNodePosition = ContentEventHandler::RawNodePosition;

using namespace dom;
using namespace widget;

LazyLogModule sIMECOLog("IMEContentObserver");
LazyLogModule sCacheLog("IMEContentObserverCache");

static const char* ToChar(bool aBool) { return aBool ? "true" : "false"; }





static Result<uint32_t, nsresult> ComputeTextLengthOfContent(
    const nsIContent& aContent, const Element* aRootElement) {
  if (const Text* textNode = Text::FromNode(aContent)) {
    return ContentEventHandler::GetNativeTextLength(*textNode);
  }
  return ContentEventHandler::GetFlatTextLengthInRange(
      RawNodePosition::Before(aContent), RawNodePosition::After(aContent),
      aRootElement);
}





NS_IMPL_CYCLE_COLLECTION_CLASS(IMEContentObserver)

NS_IMPL_CYCLE_COLLECTION_UNLINK_BEGIN(IMEContentObserver)
  nsAutoScriptBlocker scriptBlocker;

  tmp->NotifyIMEOfBlur();
  tmp->UnregisterObservers();

  NS_IMPL_CYCLE_COLLECTION_UNLINK(mRootElement)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mRootEditableNodeOrTextControlElement)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mDocShell)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mEditorBase)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mDocumentObserver)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mPendingTextChange.mStart.mContainer)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mPendingTextChange.mStart.mRef)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mPendingTextChange.mEnd.mContainer)
  NS_IMPL_CYCLE_COLLECTION_UNLINK(mPendingTextChange.mEnd.mRef)
  NS_IMPL_CYCLE_COLLECTION_UNLINK_WEAK_REFERENCE

  tmp->mIMENotificationRequests = nullptr;
  tmp->mESM = nullptr;
NS_IMPL_CYCLE_COLLECTION_UNLINK_END

NS_IMPL_CYCLE_COLLECTION_TRAVERSE_BEGIN(IMEContentObserver)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mWidget)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mFocusedWidget)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mRootElement)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mRootEditableNodeOrTextControlElement)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mDocShell)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mEditorBase)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mDocumentObserver)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mPendingTextChange.mStart.mContainer)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mPendingTextChange.mStart.mRef)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mPendingTextChange.mEnd.mContainer)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mPendingTextChange.mEnd.mRef)
NS_IMPL_CYCLE_COLLECTION_TRAVERSE_END

NS_INTERFACE_MAP_BEGIN_CYCLE_COLLECTION(IMEContentObserver)
  NS_INTERFACE_MAP_ENTRY(nsIMutationObserver)
  NS_INTERFACE_MAP_ENTRY(nsIReflowObserver)
  NS_INTERFACE_MAP_ENTRY(nsIScrollObserver)
  NS_INTERFACE_MAP_ENTRY(nsISupportsWeakReference)
  NS_INTERFACE_MAP_ENTRY_AMBIGUOUS(nsISupports, nsIReflowObserver)
NS_INTERFACE_MAP_END

NS_IMPL_CYCLE_COLLECTING_ADDREF(IMEContentObserver)
NS_IMPL_CYCLE_COLLECTING_RELEASE(IMEContentObserver)

void IMEContentObserver::Init(nsIWidget& aWidget, nsPresContext& aPresContext,
                              Element* aElement, EditorBase& aEditorBase) {
  State state = GetState();
  if (NS_WARN_IF(state == eState_Observing)) {
    return;  
  }

  bool firstInitialization = state != eState_StoppedObserving;
  if (!firstInitialization) {
    
    
    UnregisterObservers();
    Clear();
  }

  mESM = aPresContext.EventStateManager();
  mESM->OnStartToObserveContent(this);

  mWidget = &aWidget;
  mIMENotificationRequests = &mWidget->IMENotificationRequestsRef();

  if (!InitWithEditor(aPresContext, aElement, aEditorBase)) {
    MOZ_LOG(sIMECOLog, LogLevel::Error,
            ("0x%p   Init() FAILED, due to InitWithEditor() "
             "failure",
             this));
    Clear();
    return;
  }

  if (firstInitialization) {
    
    MaybeNotifyIMEOfFocusSet();
    
    
    
    
    
    return;
  }

  
  
  
  
  ObserveEditableNode();

  if (!HasPendingNotifications()) {
    return;
  }

  
  
  FlushMergeableNotifications();
}

void IMEContentObserver::OnIMEReceivedFocus(
    const IMENotificationSender& aSender) {
  MOZ_ASSERT(mQueuedSender);
  MOZ_ASSERT(mQueuedSender == &aSender);

  
  
  
  
  if (GetState() != eState_Initializing) {
    MOZ_LOG(sIMECOLog, LogLevel::Warning,
            ("0x%p   OnIMEReceivedFocus(), "
             "but the state is not \"initializing\", so does nothing",
             this));
    return;
  }

  
  
  
  if (!mRootElement) {
    MOZ_LOG(sIMECOLog, LogLevel::Warning,
            ("0x%p   OnIMEReceivedFocus(), "
             "but mRootElement has already been cleared, so does nothing",
             this));
    return;
  }

  
  ObserveEditableNode();
}

dom::Selection* IMEContentObserver::GetSelection() const {
  if (NS_WARN_IF(!mEditorBase) ||
      NS_WARN_IF(!mRootEditableNodeOrTextControlElement)) {
    return nullptr;
  }
  nsCOMPtr<nsISelectionController> selCon;
  if (mRootEditableNodeOrTextControlElement->IsElement()) {
    selCon = mEditorBase->GetSelectionController();
  } else {
    MOZ_ASSERT(mRootEditableNodeOrTextControlElement->IsDocument());
    selCon =
        mRootEditableNodeOrTextControlElement->AsDocument()->GetPresShell();
  }
  if (NS_WARN_IF(!selCon)) {
    return nullptr;
  }
  return selCon->GetSelection(nsISelectionController::SELECTION_NORMAL);
}

bool IMEContentObserver::InitWithEditor(nsPresContext& aPresContext,
                                        Element* aElement,
                                        EditorBase& aEditorBase) {
  mRootEditableNodeOrTextControlElement =
      aEditorBase.IsTextEditor()
          ? aEditorBase.GetExposedRoot()
          : IMEContentObserver::GetMostDistantInclusiveEditableAncestorNode(
                aPresContext, aElement);
  if (NS_WARN_IF(!mRootEditableNodeOrTextControlElement)) {
    return false;
  }
  MOZ_ASSERT_IF(aEditorBase.IsHTMLEditor() &&
                    mRootEditableNodeOrTextControlElement->IsInDesignMode(),
                IsForDesignMode());
  MOZ_ASSERT_IF(aEditorBase.IsHTMLEditor() &&
                    !mRootEditableNodeOrTextControlElement->IsInDesignMode(),
                !IsForDesignMode());
  MOZ_ASSERT_IF(aEditorBase.IsTextEditor(), !IsForDesignMode());

  mEditorBase = &aEditorBase;

  RefPtr<PresShell> presShell = aPresContext.GetPresShell();

  if (EditContext* editContext = aEditorBase.ComputeEditContext()) {
    mIsForEditContext = true;
    
    
    
    mRootElement = editContext->GetAssociatedElement();
    MOZ_ASSERT(mRootElement,
               "Active EditContext should always have an associated element.");
  } else {
    RefPtr selection = GetSelection();
    if (NS_WARN_IF(!selection)) {
      return false;
    }

    mRootElement = ComputeRootElement(presShell);
    
    
    if (!mRootElement && IsForDesignMode()) {
      return false;
    }
    
    if (NS_WARN_IF(!mRootElement)) {
      return false;
    }
  }

  if (mEditorBase->IsTextEditor()) {
    MOZ_ASSERT(mRootElement);
    MOZ_ASSERT(mRootElement->GetFirstChild());
    if (auto* text = Text::FromNodeOrNull(
            mRootElement ? mRootElement->GetFirstChild() : nullptr)) {
      mTextControlValueLength = ContentEventHandler::GetNativeTextLength(*text);
    }
    mIsTextControl = true;
  }

  mDocShell = aPresContext.GetDocShell();
  if (NS_WARN_IF(!mDocShell)) {
    return false;
  }

  mDocumentObserver = new DocumentObserver(*this);

  return true;
}

Element* IMEContentObserver::ComputeRootElement(PresShell* aPresShell) const {
  if (NS_WARN_IF(!aPresShell) ||
      NS_WARN_IF(!mRootEditableNodeOrTextControlElement)) {
    return nullptr;
  }
  Selection* const selection = GetSelection();
  if (NS_WARN_IF(!selection)) {
    return nullptr;
  }

  if (mEditorBase->IsTextEditor()) {
    return mEditorBase->GetRoot();  
  }

  
  
  if (const dom::Range* selRange = selection->GetRangeAt(0)) {
    MOZ_ASSERT(!mIsTextControl);
    if (NS_WARN_IF(!selRange->GetStartContainer())) {
      return nullptr;
    }

    
    
    
    
    return Element::FromNodeOrNull(
        selRange->GetStartContainer()->GetSelectionRootContent(
            aPresShell, nsINode::IgnoreOwnIndependentSelection::Yes,
            nsINode::AllowCrossShadowBoundary::No));
  }

  
  
  if (mRootEditableNodeOrTextControlElement->IsInDesignMode()) {
    MOZ_ASSERT(mRootEditableNodeOrTextControlElement->IsDocument());
    Element* const bodyElement =
        mRootEditableNodeOrTextControlElement->AsDocument()->GetBody();
    if (bodyElement && bodyElement->IsEditable()) {
      return bodyElement;
    }
    return mRootEditableNodeOrTextControlElement->AsDocument()
        ->GetRootElement();
  }

  
  return Element::FromNodeOrNull(
      mRootEditableNodeOrTextControlElement->GetSelectionRootContent(
          aPresShell, nsINode::IgnoreOwnIndependentSelection::Yes,
          nsINode::AllowCrossShadowBoundary::No));
}

void IMEContentObserver::Clear() {
  mPendingTextChange.Clear();
  mEditorBase = nullptr;
  mRootEditableNodeOrTextControlElement = nullptr;
  mRootElement = nullptr;
  mDocShell = nullptr;
  
  
  
  
  
  mDocumentObserver = nullptr;
}

void IMEContentObserver::ObserveEditableNode() {
  MOZ_RELEASE_ASSERT(mRootElement);
  MOZ_RELEASE_ASSERT(GetState() != eState_Observing);

  
  
  
  
  
  if (!mIMEHasFocus) {
    MOZ_ASSERT(!mWidget || mNeedsToNotifyIMEOfFocusSet ||
                   mSendingNotification == NOTIFY_IME_OF_FOCUS,
               "Wow, OnIMEReceivedFocus() won't be called?");
    return;
  }

  mIsObserving = true;
  if (mEditorBase) {
    mEditorBase->SetIMEContentObserver(this);
  }

  MOZ_LOG(sIMECOLog, LogLevel::Info,
          ("0x%p ObserveEditableNode(), starting to observe 0x%p (%s)", this,
           mRootElement.get(), ToString(*mRootElement).c_str()));

  
  
  
  if (!mIsForEditContext) {
    mRootElement->AddMutationObserver(this);
    
    
    Document* doc = mRootElement->GetComposedDoc();
    if (doc) {
      RefPtr<DocumentObserver> documentObserver = mDocumentObserver;
      documentObserver->Observe(doc);
    }
  }

  if (mDocShell) {
    
    
    mDocShell->AddWeakScrollObserver(this);
    mDocShell->AddWeakReflowObserver(this);
  }
}

void IMEContentObserver::NotifyIMEOfBlur() {
  
  nsCOMPtr<nsIWidget> widget;
  mWidget.swap(widget);
  mIMENotificationRequests = nullptr;

  
  if (!mIMEHasFocus) {
    return;
  }

  
  MOZ_RELEASE_ASSERT(widget);

  RefPtr<IMEContentObserver> kungFuDeathGrip(this);

  MOZ_LOG(sIMECOLog, LogLevel::Info,
          ("0x%p NotifyIMEOfBlur(), sending NOTIFY_IME_OF_BLUR", this));

  
  
  
  
  
  
  
  
  mIMEHasFocus = false;
  
  
  ClearPendingNotifications();
  IMEStateManager::NotifyIME(IMENotification(NOTIFY_IME_OF_BLUR), widget);

  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p   NotifyIMEOfBlur(), sent NOTIFY_IME_OF_BLUR", this));
}

void IMEContentObserver::UnregisterObservers() {
  if (!mIsObserving) {
    return;
  }

  MOZ_LOG(sIMECOLog, LogLevel::Info,
          ("0x%p UnregisterObservers(), stop observing 0x%p (%s)", this,
           mRootElement.get(),
           mRootElement ? ToString(*mRootElement).c_str() : "nullptr"));

  
  
  
  if (NeedsTextChangeNotification()) {
    FlushPendingTextChange();
    if (mNeedsToNotifyIMEOfTextChange &&
        NS_WARN_IF(!mTextChangeData.IsValid())) {
      MOZ_LOG_FMT(sIMECOLog, LogLevel::Error,
                  "{}   UnregisterObservers(), FAILED, due to failing to "
                  "compute the pending text change, IME won't be notified of "
                  "it",
                  static_cast<void*>(this));
    }
  }
  mPendingTextChange.Clear();
  if (!mTextChangeData.IsValid()) {
    mNeedsToNotifyIMEOfTextChange = false;
  }

  mIsObserving = false;
  mSelectionData.Clear();
  mFocusedWidget = nullptr;

  if (mEditorBase) {
    mEditorBase->SetIMEContentObserver(nullptr);
  }

  if (mRootElement) {
    mRootElement->RemoveMutationObserver(this);
  }

  if (mDocumentObserver) {
    RefPtr<DocumentObserver> documentObserver = mDocumentObserver;
    documentObserver->StopObserving();
  }

  if (mDocShell) {
    mDocShell->RemoveWeakScrollObserver(this);
    mDocShell->RemoveWeakReflowObserver(this);
  }
}

nsPresContext* IMEContentObserver::GetPresContext() const {
  return mESM ? mESM->GetPresContext() : nullptr;
}

void IMEContentObserver::Destroy() {
  

  
  
  
  NotifyIMEOfBlur();
  UnregisterObservers();
  Clear();

  mWidget = nullptr;
  mIMENotificationRequests = nullptr;

  if (mESM) {
    mESM->OnStopObservingContent(this);
    mESM = nullptr;
  }
}

bool IMEContentObserver::Destroyed() const { return !mWidget; }

void IMEContentObserver::DisconnectFromEventStateManager() { mESM = nullptr; }

bool IMEContentObserver::MaybeReinitialize(nsIWidget& aWidget,
                                           nsPresContext& aPresContext,
                                           Element* aElement,
                                           EditorBase& aEditorBase) {
  if (!IsObservingElement(aPresContext, aElement)) {
    return false;
  }

  if (GetState() == eState_StoppedObserving) {
    Init(aWidget, aPresContext, aElement, aEditorBase);
  }
  return IsObserving(aPresContext, aElement);
}

bool IMEContentObserver::IsObserving(const nsPresContext& aPresContext,
                                     const Element* aElement) const {
  if (GetState() != eState_Observing) {
    return false;
  }
  
  
  
  const auto* const textControlElement =
      TextControlElement::FromNodeOrNull(aElement);
  if (!textControlElement ||
      !textControlElement->IsSingleLineTextControlOrTextArea()) {
    if (mIsTextControl) {
      return false;
    }
  }
  
  
  
  else if (!mIsTextControl) {
    return false;
  }
  const bool hasEditContext =
      aElement && aElement->HasFlag(ELEMENT_HAS_EDIT_CONTEXT);
  if (hasEditContext != mIsForEditContext) {
    
    
    
    return false;
  }
  return IsObservingElement(aPresContext, aElement);
}

bool IMEContentObserver::IsBeingInitializedFor(
    const nsPresContext& aPresContext, const Element* aElement,
    const EditorBase& aEditorBase) const {
  return GetState() == eState_Initializing && mEditorBase == &aEditorBase &&
         IsObservingElement(aPresContext, aElement);
}

bool IMEContentObserver::IsObserving(
    const TextComposition& aTextComposition) const {
  if (GetState() != eState_Observing) {
    return false;
  }
  nsPresContext* const presContext = aTextComposition.GetPresContext();
  if (NS_WARN_IF(!presContext)) {
    return false;
  }
  if (presContext != GetPresContext()) {
    return false;  
  }
  auto* const elementHavingComposition =
      Element::FromNodeOrNull(aTextComposition.GetEventTargetNode());
  bool isObserving = IsObservingElement(*presContext, elementHavingComposition);
#ifdef DEBUG
  if (isObserving) {
    if (mIsTextControl) {
      MOZ_ASSERT(elementHavingComposition);
      MOZ_ASSERT(elementHavingComposition->IsTextControlElement(),
                 "Should've never started to observe non-text-control element");
      
      
      
      
      
      
      NS_ASSERTION(static_cast<TextControlElement*>(elementHavingComposition)
                       ->IsSingleLineTextControlOrTextArea(),
                   "Should've stopped observing when the type is changed");
      NS_ASSERTION(!elementHavingComposition->IsInDesignMode(),
                   "Should've stopped observing when the design mode started");
    } else if (elementHavingComposition) {
      NS_ASSERTION(
          !elementHavingComposition->IsTextControlElement() ||
              !static_cast<TextControlElement*>(elementHavingComposition)
                   ->IsSingleLineTextControlOrTextArea(),
          "Should've never started to observe text-control element or "
          "stopped observing it when the type is changed");
    } else {
      MOZ_ASSERT(presContext->GetPresShell());
      MOZ_ASSERT(presContext->GetPresShell()->GetDocument());
      NS_ASSERTION(
          presContext->GetPresShell()->GetDocument()->IsInDesignMode(),
          "Should be observing entire the document only in the design mode");
    }
  }
#endif  
  return isObserving;
}

IMEContentObserver::State IMEContentObserver::GetState() const {
  if (!mRootElement || !mRootEditableNodeOrTextControlElement) {
    return eState_NotObserving;  
  }
  if (!mRootElement->IsInComposedDoc()) {
    
    return eState_StoppedObserving;
  }
  return mIsObserving ? eState_Observing : eState_Initializing;
}

bool IMEContentObserver::IsObservingElement(const nsPresContext& aPresContext,
                                            const Element* aElement) const {
  MOZ_ASSERT_IF(aElement,
                aElement->GetPresContext(
                    Element::PresContextFor::eForComposedDoc) == &aPresContext);

  if (GetPresContext() != &aPresContext) {
    return false;
  }
  
  
  
  if (mIsTextControl) {
    return !aElement->IsInDesignMode() &&
           aElement == mRootEditableNodeOrTextControlElement;
  }
  if (!mRootEditableNodeOrTextControlElement || !mRootElement) [[unlikely]] {
    return false;
  }
  
  
  
  
  
  
  if (!mRootElement->IsInclusiveDescendantOf(
          mRootEditableNodeOrTextControlElement)) [[unlikely]] {
    return false;
  }
  
  
  
  if (IsForDesignMode()) {
    
    
    
    
    if (!mRootEditableNodeOrTextControlElement->IsInDesignMode()) {
      return false;
    }
    
    
    return mRootElement && (!aElement || aElement->IsInDesignMode()) &&
           mRootElement == ComputeRootElement(aPresContext.GetPresShell());
  }

  
  
  
  
  return mRootEditableNodeOrTextControlElement ==
         IMEContentObserver::GetMostDistantInclusiveEditableAncestorNode(
             aPresContext, aElement);
}


nsINode* IMEContentObserver::GetMostDistantInclusiveEditableAncestorNode(
    const nsPresContext& aPresContext, const Element* aElement) {
  if (aElement) {
    
    
    if (aElement->IsInDesignMode()) {
      return aElement->GetComposedDoc();
    }
    
    return aElement->GetEditingHost();
  }

  return aPresContext.Document() && aPresContext.Document()->IsInDesignMode()
             ? aPresContext.Document()
             : nullptr;
}

bool IMEContentObserver::IsEditorHandlingEventForComposition() const {
  if (!mWidget) {
    return false;
  }
  RefPtr<TextComposition> composition =
      IMEStateManager::GetTextCompositionFor(mWidget);
  if (!composition) {
    return false;
  }
  return composition->EditorIsHandlingLatestChange();
}

bool IMEContentObserver::IsPreparingTextEditor() const {
  if (!mIsTextControl || !mRootEditableNodeOrTextControlElement) [[unlikely]] {
    return false;
  }
  const auto* textControl =
      TextControlElement::FromNode(mRootEditableNodeOrTextControlElement);
  MOZ_ASSERT(textControl);
  const auto* state = textControl->GetTextControlState();
  if (!state) [[unlikely]] {
    return false;
  }
  return state->IsPreparingEditor();
}

bool IMEContentObserver::IsEditorComposing() const {
  
  
  
  
  if (NS_WARN_IF(!mEditorBase)) {
    return false;
  }
  return mEditorBase->IsIMEComposing();
}

nsresult IMEContentObserver::GetSelectionAndRoot(Selection** aSelection,
                                                 Element** aRootElement) const {
  auto* selection = GetSelection();
  if (!selection || !mRootElement) {
    return NS_ERROR_NOT_AVAILABLE;
  }

  NS_ASSERTION(mRootElement, "uninitialized content observer");
  NS_ADDREF(*aSelection = selection);
  NS_ADDREF(*aRootElement = mRootElement);
  return NS_OK;
}

void IMEContentObserver::OnSelectionChange(Selection& aSelection) {
  if (!mIsObserving || !mWidget) {
    return;
  }
  if (mIsForEditContext) {
    
    
    
    return;
  }

  bool duringComposition = IsEditorComposing();
  bool causedByComposition =
      IsEditorHandlingEventForComposition() ||
      
      
      (mIsTextControl && duringComposition && IsPreparingTextEditor());
  bool causedBySelectionEvent = TextComposition::IsHandlingSelectionEvent();
  MaybeNotifyIMEOfSelectionChange(causedByComposition, causedBySelectionEvent,
                                  duringComposition);
}

void IMEContentObserver::ScrollPositionChanged() {
  if (!NeedsLayoutChangeNotification()) {
    return;
  }

  
  
  
  MaybeNotifyIMEOfLayoutChange(Immediately::No);
}

NS_IMETHODIMP
IMEContentObserver::Reflow(DOMHighResTimeStamp aStart,
                           DOMHighResTimeStamp aEnd) {
  if (!NeedsLayoutChangeNotification()) {
    return NS_OK;
  }

  MaybeNotifyIMEOfLayoutChange(Immediately::Yes);
  return NS_OK;
}

NS_IMETHODIMP
IMEContentObserver::ReflowInterruptible(DOMHighResTimeStamp aStart,
                                        DOMHighResTimeStamp aEnd) {
  if (!NeedsLayoutChangeNotification()) {
    return NS_OK;
  }

  MaybeNotifyIMEOfLayoutChange(Immediately::Yes);
  return NS_OK;
}

nsresult IMEContentObserver::HandleQueryContentEvent(
    WidgetQueryContentEvent* aEvent) {
  
  
  
  
  
  
  
  
  const bool isSelectionCacheAvailable =
      mSelectionData.IsInitialized() && !mNeedsToNotifyIMEOfSelectionChange;
  if (isSelectionCacheAvailable && aEvent->mMessage == eQuerySelectedText &&
      aEvent->mInput.mSelectionType == SelectionType::eNormal) {
    aEvent->EmplaceReply();
    if (mSelectionData.HasRange()) {
      aEvent->mReply->mOffsetAndData.emplace(mSelectionData.mOffset,
                                             mSelectionData.String(),
                                             OffsetAndDataFor::SelectedString);
      aEvent->mReply->mReversed = mSelectionData.mReversed;
    }
    aEvent->mReply->mContentsRoot = mRootElement;
    aEvent->mReply->mWritingMode = mSelectionData.GetWritingMode();
    
    
    
    
    
    aEvent->mReply->mIsEditableContent = true;
    MOZ_LOG(sIMECOLog, LogLevel::Debug,
            ("0x%p HandleQueryContentEvent(aEvent={ "
             "mMessage=%s, mReply=%s })",
             this, ToChar(aEvent->mMessage), ToString(aEvent->mReply).c_str()));
    return NS_OK;
  }

  MOZ_LOG(sIMECOLog, LogLevel::Info,
          ("0x%p HandleQueryContentEvent(aEvent={ mMessage=%s })", this,
           ToChar(aEvent->mMessage)));

  
  
  
  
  
  
  
  
  
  if (aEvent->mInput.mRelativeToInsertionPoint &&
      aEvent->mInput.IsValidEventMessage(aEvent->mMessage)) {
    RefPtr<TextComposition> composition =
        IMEStateManager::GetTextCompositionFor(aEvent->mWidget);
    if (composition) {
      uint32_t compositionStart = composition->NativeOffsetOfStartComposition();
      if (NS_WARN_IF(!aEvent->mInput.MakeOffsetAbsolute(compositionStart))) {
        return NS_ERROR_FAILURE;
      }
    } else if (isSelectionCacheAvailable && mSelectionData.HasRange()) {
      const uint32_t selectionStart = mSelectionData.mOffset;
      if (NS_WARN_IF(!aEvent->mInput.MakeOffsetAbsolute(selectionStart))) {
        return NS_ERROR_FAILURE;
      }
    }
  }

  AutoRestore<bool> handling(mIsHandlingQueryContentEvent);
  mIsHandlingQueryContentEvent = true;
  ContentEventHandler handler(GetPresContext());
  nsresult rv = handler.HandleQueryContentEvent(aEvent);
  if (NS_WARN_IF(Destroyed())) {
    
    
    aEvent->mReply.reset();
    MOZ_LOG(sIMECOLog, LogLevel::Warning,
            ("0x%p   HandleQueryContentEvent(), WARNING, "
             "IMEContentObserver has been destroyed during the query, "
             "making the query fail",
             this));
    return rv;
  }

  if (aEvent->Succeeded() &&
      NS_WARN_IF(aEvent->mReply->mContentsRoot != mRootElement)) {
    
    aEvent->mReply.reset();
  }
  return rv;
}

nsresult IMEContentObserver::MaybeHandleSelectionEvent(
    nsPresContext* aPresContext, WidgetSelectionEvent* aEvent) {
  MOZ_ASSERT(aEvent);
  MOZ_ASSERT(aEvent->mMessage == eSetSelection);
  if (mIsForEditContext) {
    
    
    
    NS_WARNING_ASSERTION(!mNeedsToNotifyIMEOfSelectionChange,
                         "Selection cache has not been updated yet");
  } else {
    NS_ASSERTION(!mNeedsToNotifyIMEOfSelectionChange,
                 "Selection cache has not been updated yet");
  }

  MOZ_LOG_FMT(sIMECOLog, LogLevel::Debug,
              "{} MaybeHandleSelectionEvent(aEvent={{ "
              "mMessage={}, mOffset={}, mLength={}, mDirection={}, "
              "mExpandToClusterBoundary={} }}), "
              "mSelectionData={}",
              static_cast<void*>(this), ToChar(aEvent->mMessage),
              aEvent->mOffset, aEvent->mLength, aEvent->mDirection,
              aEvent->mExpandToClusterBoundary, ToString(mSelectionData));

  
  
  
  
  
  
  if (!mNeedsToNotifyIMEOfSelectionChange && mSelectionData.IsInitialized() &&
      mSelectionData.HasRange() &&
      mSelectionData.StartOffset() == aEvent->mOffset &&
      mSelectionData.Length() == aEvent->mLength &&
      mSelectionData.mReversed == aEvent->IsReversed()) {
    if (RefPtr<Selection> selection = GetSelection()) {
      selection->ScrollIntoView(nsISelectionController::SELECTION_FOCUS_REGION);
    }
    aEvent->mSucceeded = true;
    return NS_OK;
  }

  ContentEventHandler handler(aPresContext);
  return handler.OnSelectionEvent(aEvent);
}

bool IMEContentObserver::OnMouseButtonEvent(nsPresContext& aPresContext,
                                            WidgetMouseEvent& aMouseEvent) {
  if (!mIMENotificationRequests ||
      !mIMENotificationRequests->contains(
          IMENotificationRequest::MouseEventOnChar)) {
    return false;
  }
  if (!aMouseEvent.IsTrusted() || aMouseEvent.DefaultPrevented() ||
      !aMouseEvent.mWidget) {
    return false;
  }
  
  switch (aMouseEvent.mMessage) {
    case eMouseUp:
    case eMouseDown:
      break;
    default:
      return false;
  }
  if (NS_WARN_IF(!mWidget) || NS_WARN_IF(mWidget->Destroyed())) {
    return false;
  }

  WidgetQueryContentEvent queryCharAtPointEvent(true, eQueryCharacterAtPoint,
                                                aMouseEvent.mWidget);
  queryCharAtPointEvent.mRefPoint = aMouseEvent.mRefPoint;
  ContentEventHandler handler(&aPresContext);
  handler.OnQueryCharacterAtPoint(&queryCharAtPointEvent);
  if (NS_WARN_IF(queryCharAtPointEvent.Failed()) ||
      queryCharAtPointEvent.DidNotFindChar()) {
    return false;
  }

  
  
  if (!mWidget || NS_WARN_IF(mWidget->Destroyed())) {
    return false;
  }

  
  
  nsIWidget* topLevelWidget = mWidget->GetTopLevelWidget();
  if (topLevelWidget && topLevelWidget != mWidget) {
    queryCharAtPointEvent.mReply->mRect.MoveBy(
        topLevelWidget->WidgetToScreenOffset() -
        mWidget->WidgetToScreenOffset());
  }
  
  
  if (aMouseEvent.mWidget != mWidget) {
    queryCharAtPointEvent.mRefPoint +=
        aMouseEvent.mWidget->WidgetToScreenOffset() -
        mWidget->WidgetToScreenOffset();
  }

  IMENotification notification(NOTIFY_IME_OF_MOUSE_BUTTON_EVENT);
  notification.mMouseButtonEventData.emplace(
      IMENotification::MouseButtonEventData{
          aMouseEvent.mMessage, queryCharAtPointEvent.mReply->StartOffset(),
          queryCharAtPointEvent.mRefPoint, queryCharAtPointEvent.mReply->mRect,
          aMouseEvent.mButton, aMouseEvent.mButtons, aMouseEvent.mModifiers});

  nsresult rv = IMEStateManager::NotifyIME(notification, mWidget);
  if (NS_WARN_IF(NS_FAILED(rv))) {
    return false;
  }

  bool consumed = (rv == NS_SUCCESS_EVENT_CONSUMED);
  if (consumed) {
    aMouseEvent.PreventDefault();
  }
  return consumed;
}

void IMEContentObserver::CharacterDataWillChange(
    nsIContent* aContent, const CharacterDataChangeInfo& aInfo) {
  if (!NeedsTextChangeNotification() || !aContent->IsText() ||
      !nsContentUtils::IsInSameAnonymousTree(mRootElement, aContent)) {
    
    
    return;
  }
  MOZ_ASSERT(mPreCharacterDataChangeLength < 0,
             "CharacterDataChanged() should've reset "
             "mPreCharacterDataChangeLength");

  mPreCharacterDataChangeLength = ContentEventHandler::GetNativeTextLength(
      *aContent->AsText(), aInfo.mChangeStart, aInfo.mChangeEnd);
  MOZ_ASSERT(
      mPreCharacterDataChangeLength >= aInfo.mChangeEnd - aInfo.mChangeStart,
      "The computed length must be same as or larger than XP length");
}

void IMEContentObserver::CharacterDataChanged(
    nsIContent* aContent, const CharacterDataChangeInfo& aInfo) {
  if (!aContent->IsText() ||
      !nsContentUtils::IsInSameAnonymousTree(mRootElement, aContent)) {
    
    
    return;
  }

  
  
  if (mWidget && !IsEditorHandlingEventForComposition()) {
    if (RefPtr<TextComposition> composition =
            IMEStateManager::GetTextCompositionFor(mWidget)) {
      composition->OnCharacterDataChanged(*aContent->AsText(), aInfo);
    }
  }

  const Text& text = *aContent->AsText();
  mPendingTextChange.CharacterDataChanged(text, aInfo);

  if (!NeedsTextChangeNotification()) {
    return;
  }

  const int64_t removedLength = mPreCharacterDataChangeLength;
  mPreCharacterDataChangeLength = -1;

  MOZ_ASSERT(removedLength >= 0,
             "mPreCharacterDataChangeLength should've been set by "
             "CharacterDataWillChange()");
  if (NS_WARN_IF(removedLength < 0)) {
    return;
  }

  const uint32_t replacedEnd = aInfo.mChangeStart + aInfo.mReplaceLength;
  const uint32_t addedLength = ContentEventHandler::GetNativeTextLength(
      text, aInfo.mChangeStart, replacedEnd);
  if (!removedLength && !addedLength) {
    return;
  }

  AddPendingTextChange(
      RawRangeBoundary(aContent, aInfo.mChangeStart,
                       RangeBoundarySetBy::Offset),
      RawRangeBoundary(aContent, replacedEnd, RangeBoundarySetBy::Offset),
      static_cast<int64_t>(addedLength) - removedLength, DOMChanged::Yes);
}

void IMEContentObserver::EditContextTextChanged(uint32_t aRangeStart,
                                                uint32_t aRangeEnd,
                                                const nsAString& aText) {
  TextChangeData data(aRangeStart, aRangeEnd, aRangeStart + aText.Length(),
                      IsEditorHandlingEventForComposition(),
                      IsEditorComposing());
  MaybeNotifyIMEOfTextChange(data);
}

void IMEContentObserver::EditContextSelectionChanged() {
  bool causedByComposition = IsEditorHandlingEventForComposition();
  bool causedBySelectionEvent = TextComposition::IsHandlingSelectionEvent();
  bool duringComposition = IsEditorComposing();
  MaybeNotifyIMEOfSelectionChange(causedByComposition, causedBySelectionEvent,
                                  duringComposition);
}

void IMEContentObserver::EditContextPositionChanged() {
  MaybeNotifyIMEOfLayoutChange(Immediately::No);
}

void IMEContentObserver::ContentAdded(nsINode* aContainer,
                                      nsIContent* aFirstContent,
                                      nsIContent* aLastContent) {
  if (!NeedsTextChangeNotification() ||
      !nsContentUtils::IsInSameAnonymousTree(mRootElement, aFirstContent)) {
    return;
  }

  
  
  if (aFirstContent == aLastContent) {
    if (const auto* brElement = HTMLBRElement::FromNode(aFirstContent)) {
      if (MOZ_LIKELY(!brElement->HasChildNodes()) &&
          (brElement->IsPaddingForEmptyEditor() ||
           brElement->IsPaddingForEmptyLastLine())) {
        return;
      }
    }
  }

  MOZ_ASSERT_IF(aFirstContent, aFirstContent->GetParentNode() == aContainer);
  MOZ_ASSERT_IF(aLastContent, aLastContent->GetParentNode() == aContainer);

  const Result<uint32_t, nsresult> lengthOrError =
      aFirstContent == aLastContent
          ? ComputeTextLengthOfContent(*aFirstContent, mRootElement)
          : ContentEventHandler::GetFlatTextLengthInRange(
                RawNodePosition::Before(*aFirstContent),
                RawNodePosition::After(*aLastContent), mRootElement);
  if (NS_WARN_IF(lengthOrError.isErr()) || !lengthOrError.inspect()) {
    return;
  }

  AddPendingTextChange(
      RawRangeBoundary(aContainer, aFirstContent->GetPreviousSibling()),
      RawRangeBoundary(aContainer, aLastContent), lengthOrError.inspect(),
      DOMChanged::Yes);
}

void IMEContentObserver::ContentAppended(nsIContent* aFirstNewContent,
                                         const ContentAppendInfo&) {
  nsIContent* parent = aFirstNewContent->GetParent();
  MOZ_ASSERT(parent);
  ContentAdded(parent, aFirstNewContent, parent->GetLastChild());
}

void IMEContentObserver::ContentInserted(nsIContent* aChild,
                                         const ContentInsertInfo&) {
  MOZ_ASSERT(aChild);
  ContentAdded(aChild->GetParentNode(), aChild, aChild);
}

void IMEContentObserver::ContentWillBeRemoved(nsIContent* aChild,
                                              const ContentRemoveInfo&) {
  
  
  
  
  
  
  if (mRootElement) {
    mPendingTextChange.ContentWillBeRemoved(*aChild, *mRootElement);
  }

  if (!NeedsTextChangeNotification() ||
      !nsContentUtils::IsInSameAnonymousTree(mRootElement, aChild)) {
    return;
  }

  
  
  if (const auto* brElement = HTMLBRElement::FromNode(aChild)) {
    if (MOZ_LIKELY(!brElement->HasChildNodes()) &&
        (brElement->IsPaddingForEmptyEditor() ||
         brElement->IsPaddingForEmptyLastLine())) {
      return;
    }
  }

  const Result<uint32_t, nsresult> lengthOrError =
      ComputeTextLengthOfContent(*aChild, mRootElement);
  if (NS_WARN_IF(lengthOrError.isErr()) || !lengthOrError.inspect()) {
    return;
  }

  
  const RawRangeBoundary point(aChild->GetParentNode(),
                               aChild->GetPreviousSibling());
  AddPendingTextChange(point, point,
                       -static_cast<int64_t>(lengthOrError.inspect()),
                       DOMChanged::No);
}

void IMEContentObserver::AddPendingTextChange(
    const RawRangeBoundary& aStart, const RawRangeBoundary& aEnd,
    int64_t aDifference, [[maybe_unused]] DOMChanged aDOMChanged) {
  MOZ_ASSERT(mRootElement);
  MOZ_ASSERT(aStart.IsSet());
  MOZ_ASSERT(aEnd.IsSet());

#ifdef DEBUG
  if (!mPendingTextChange.HasChange() &&
      StaticPrefs::test_ime_content_observer_assert_valid_cache()) {
    const Result<uint32_t, nsresult> lengthOrError =
        ContentEventHandler::GetFlatTextLengthInRange(
            RawNodePosition::BeforeFirstContentOf(*mRootElement),
            RawNodePosition::AtEndOf(*mRootElement), mRootElement);
    MOZ_ASSERT(lengthOrError.isOk());
    if (lengthOrError.isOk()) {
      mPendingTextChange.mFlatTextLengthBeforeChange =
          Some(static_cast<uint32_t>(
              lengthOrError.inspect() -
              (aDOMChanged == DOMChanged::Yes ? aDifference : 0)));
    }
  }
#endif  

  if (!mPendingTextChange.HasChange()) {
    mPendingTextChange.mStart.Set(aStart);
    mPendingTextChange.mEnd.Set(aEnd);
  } else {
    
    
    
    const Maybe<int32_t> orderToEnd =
        mPendingTextChange.mEnd.Compare(aStart, *mRootElement);
    if (orderToEnd.isSome() && *orderToEnd >= 0) {
      mPendingTextChange.mEnd.Set(aEnd);
    } else {
      const Maybe<int32_t> orderToStart =
          orderToEnd.isSome()
              ? mPendingTextChange.mStart.Compare(aStart, *mRootElement)
              : Nothing();
      if (orderToStart.isNothing()) [[unlikely]] {
        
        MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                    "{}   AddPendingTextChange(), Warning, notifying IME of a "
                    "change of all content due to failing to compare aStart={} "
                    "with the pending text change",
                    static_cast<void*>(this), ToString(aStart));
        mPendingTextChange.SetToAllContentOf(*mRootElement);
      } else if (*orderToStart < 0) {
        mPendingTextChange.mStart.Set(aStart);
      }
    }
  }
  mPendingTextChange.mDifference += aDifference;
  mPendingTextChange.MergeCompositionState(
      IsEditorHandlingEventForComposition(), IsEditorComposing());

  MOZ_LOG_FMT(sCacheLog, LogLevel::Debug,
              "{} AddPendingTextChange(aStart={}, aEnd={}, aDifference={}), "
              "mPendingTextChange={{ mStart={}, mEnd={}, mDifference={} }}",
              static_cast<void*>(this), ToString(aStart), ToString(aEnd),
              aDifference, ToString(mPendingTextChange.mStart.AsRaw()),
              ToString(mPendingTextChange.mEnd.AsRaw()),
              mPendingTextChange.mDifference);

  PostTextChangeNotification();
  FlushMergeableNotifications();
}

void IMEContentObserver::FlushPendingTextChange() {
  if (!mPendingTextChange.HasChange()) {
    return;
  }

  PendingTextChange pendingTextChange = mPendingTextChange;
  mPendingTextChange.Clear();

  if (NS_WARN_IF(!mRootElement)) {
    return;
  }

  if (NS_WARN_IF(!pendingTextChange.mStart.IsValidIn(*mRootElement)) ||
      NS_WARN_IF(!pendingTextChange.mEnd.IsValidIn(*mRootElement))) {
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                "{}   FlushPendingTextChange(), Warning, notifying IME of a "
                "change of all content due to the pending text change having "
                "an invalid boundary",
                static_cast<void*>(this));
    pendingTextChange.SetToAllContentOf(*mRootElement);
  }
  pendingTextChange.MoveOutOfNonContainerElements(*mRootElement);

  Result<std::pair<uint32_t, uint32_t>, nsresult> startOffsetAndLengthOrError =
      pendingTextChange.ComputeStartOffsetAndLength(*mRootElement);
  if (startOffsetAndLengthOrError.isErr()) [[unlikely]] {
    
    
    
    
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Error,
                "{}   FlushPendingTextChange(), FAILED, due to failing to "
                "compute the range of the pending text change {{ mStart={}, "
                "mEnd={}, mDifference={} }}, notifying IME of a change of all "
                "content",
                static_cast<void*>(this),
                ToString(pendingTextChange.mStart.AsRaw()),
                ToString(pendingTextChange.mEnd.AsRaw()),
                pendingTextChange.mDifference);
    MOZ_ASSERT_UNREACHABLE("Failed to compute the range of the pending change");
    pendingTextChange.SetToAllContentOf(*mRootElement);
    startOffsetAndLengthOrError =
        pendingTextChange.ComputeStartOffsetAndLength(*mRootElement);
    if (NS_WARN_IF(startOffsetAndLengthOrError.isErr())) {
      return;
    }
  }
  const auto [startOffset, addedLength] = startOffsetAndLengthOrError.inspect();
  const int64_t addedEndOffset =
      static_cast<int64_t>(startOffset) + addedLength;
  
  
  
  int64_t removedEndOffset = addedEndOffset - pendingTextChange.mDifference;

#ifdef DEBUG
  if (pendingTextChange.mFlatTextLengthBeforeChange.isSome()) {
    const Result<uint32_t, nsresult> lengthOrError =
        ContentEventHandler::GetFlatTextLengthInRange(
            RawNodePosition::BeforeFirstContentOf(*mRootElement),
            RawNodePosition::AtEndOf(*mRootElement), mRootElement);
    MOZ_ASSERT(lengthOrError.isOk());
    MOZ_ASSERT(static_cast<int64_t>(lengthOrError.inspect()) -
                       *pendingTextChange.mFlatTextLengthBeforeChange ==
                   pendingTextChange.mDifference,
               "The sum of the differences should be same as the difference of "
               "the flattened text length");
    const Result<uint32_t, nsresult> endOffsetOrError =
        ContentEventHandler::GetFlatTextLengthInRange(
            RawNodePosition::BeforeFirstContentOf(*mRootElement),
            RawNodePosition(pendingTextChange.mEnd.AsRaw()), mRootElement);
    MOZ_ASSERT(endOffsetOrError.isOk());
    MOZ_ASSERT(endOffsetOrError.inspect() == addedEndOffset,
               "The end offset should be same as the offset computed from the "
               "start of the root");
    MOZ_ASSERT(removedEndOffset >= startOffset);
  }
#endif  

  if (NS_WARN_IF(removedEndOffset < startOffset)) {
    
    removedEndOffset = startOffset;
  }
  if (NS_WARN_IF(addedEndOffset > UINT32_MAX) ||
      NS_WARN_IF(removedEndOffset > UINT32_MAX)) {
    return;
  }

  TextChangeData data(startOffset, static_cast<uint32_t>(removedEndOffset),
                      static_cast<uint32_t>(addedEndOffset), false, false);
  data.mCausedOnlyByComposition = pendingTextChange.mCausedOnlyByComposition;
  data.mIncludingChangesDuringComposition =
      pendingTextChange.mIncludingChangesDuringComposition;
  data.mIncludingChangesWithoutComposition =
      pendingTextChange.mIncludingChangesWithoutComposition;
  MOZ_LOG_FMT(sCacheLog, LogLevel::Info, "{} FlushPendingTextChange(), data={}",
              static_cast<void*>(this), ToString(data));
  MergeTextChangeData(data);
}

MOZ_CAN_RUN_SCRIPT_BOUNDARY void IMEContentObserver::ParentChainChanged(
    nsIContent* aContent) {
  MOZ_ASSERT(aContent);
  
  
  
  
  
  
  
  
  
  
  
  
  
  MOZ_ASSERT(mIsObserving);
  OwningNonNull<IMEContentObserver> observer(*this);
  IMEStateManager::OnParentChainChangedOfObservingElement(observer, *aContent);
}

void IMEContentObserver::BeginDocumentUpdate() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug, ("0x%p BeginDocumentUpdate()", this));
}

void IMEContentObserver::EndDocumentUpdate() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug, ("0x%p EndDocumentUpdate()", this));
}

void IMEContentObserver::SuppressNotifyingIME() {
  mSuppressNotifications++;

  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p SuppressNotifyingIME(), mSuppressNotifications=%u", this,
           mSuppressNotifications));
}

void IMEContentObserver::UnsuppressNotifyingIME() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p UnsuppressNotifyingIME(), mSuppressNotifications=%u", this,
           mSuppressNotifications));
  if (!mSuppressNotifications || --mSuppressNotifications) {
    return;
  }
  FlushMergeableNotifications();
}

void IMEContentObserver::OnEditActionHandled() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug, ("0x%p OnEditActionHandled()", this));
  FlushMergeableNotifications();
}

void IMEContentObserver::BeforeEditAction() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug, ("0x%p BeforeEditAction()", this));
}

void IMEContentObserver::CancelEditAction() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug, ("0x%p CancelEditAction()", this));
  FlushMergeableNotifications();
}

bool IMEContentObserver::EditorIsHandlingEditSubAction() const {
  return mEditorBase && mEditorBase->IsInEditSubAction();
}

void IMEContentObserver::PostFocusSetNotification() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p PostFocusSetNotification()", this));

  mNeedsToNotifyIMEOfFocusSet = true;
}

void IMEContentObserver::PostTextChangeNotification() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p PostTextChangeNotification(mTextChangeData=%s)", this,
           ToString(mTextChangeData).c_str()));

  MOZ_ASSERT(mTextChangeData.IsValid() || mPendingTextChange.HasChange(),
             "mTextChangeData or mPendingTextChange must have text change");
  mNeedsToNotifyIMEOfTextChange = true;
  
  
  
  
  
  
  
  
  
  mNeedsToNotifyIMEOfSelectionChange = true;
}

void IMEContentObserver::PostSelectionChangeNotification() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p PostSelectionChangeNotification(), mSelectionData={ "
           "mCausedByComposition=%s, mCausedBySelectionEvent=%s }",
           this, ToChar(mSelectionData.mCausedByComposition),
           ToChar(mSelectionData.mCausedBySelectionEvent)));

  mNeedsToNotifyIMEOfSelectionChange = true;
}

void IMEContentObserver::MaybeNotifyIMEOfFocusSet() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p MaybeNotifyIMEOfFocusSet()", this));

  PostFocusSetNotification();
  FlushMergeableNotifications();
}

void IMEContentObserver::MaybeNotifyIMEOfTextChange(
    const TextChangeData& aTextChangeData) {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p MaybeNotifyIMEOfTextChange(aTextChangeData=%s)", this,
           ToString(aTextChangeData).c_str()));

  MergeTextChangeData(aTextChangeData);
  PostTextChangeNotification();
  FlushMergeableNotifications();
}

void IMEContentObserver::MergeTextChangeData(
    const TextChangeData& aTextChangeData) {
  if (mEditorBase && mEditorBase->IsTextEditor()) {
    MOZ_DIAGNOSTIC_ASSERT(static_cast<int64_t>(mTextControlValueLength) +
                              aTextChangeData.Difference() >=
                          0);
    mTextControlValueLength += aTextChangeData.Difference();
  }
  mTextChangeData += aTextChangeData;
}

void IMEContentObserver::CancelNotifyingIMEOfTextChange() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p CancelNotifyingIMEOfTextChange()", this));
  ClearNotifyingIMEOfTextChange();
}

void IMEContentObserver::MaybeNotifyIMEOfSelectionChange(
    bool aCausedByComposition, bool aCausedBySelectionEvent,
    bool aOccurredDuringComposition) {
  MOZ_LOG_FMT(sIMECOLog, LogLevel::Info,
              "{} MaybeNotifyIMEOfSelectionChange(aCausedByComposition={}, "
              "aCausedBySelectionEvent={}, aOccurredDuringComposition={})",
              static_cast<void*>(this), TrueOrFalse(aCausedByComposition),
              TrueOrFalse(aCausedBySelectionEvent),
              TrueOrFalse(aOccurredDuringComposition));

  mSelectionData.AssignReason(aCausedByComposition, aCausedBySelectionEvent,
                              aOccurredDuringComposition);
  PostSelectionChangeNotification();
  FlushMergeableNotifications();
}

void IMEContentObserver::MaybeNotifyIMEOfLayoutChange(
    Immediately aImmediately) {
  MOZ_LOG(sIMECOLog, LogLevel::Verbose,
          ("0x%p MaybeNotifyIMEOfLayoutChange()", this));

  PostLayoutChangeNotification(aImmediately);
  FlushMergeableNotifications();
}

void IMEContentObserver::CancelNotifyingIMEOfLayoutChange() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p CancelNotifyIMEOfLayoutChange()", this));
  ClearNotifyingIMEOfLayoutChange();
}

void IMEContentObserver::MaybeNotifyCompositionEventHandled(
    EventMessage aEventMessage) {
  MOZ_LOG_FMT(sIMECOLog, LogLevel::Info,
              "{} MaybeNotifyCompositionEventHandled(aEventMessage={})",
              static_cast<void*>(this), ToChar(aEventMessage));

  PostCompositionEventHandledNotification();
  FlushMergeableNotifications();
}

bool IMEContentObserver::UpdateSelectionCache() {
  mSelectionData.ClearSelectionData();

  
  
  WidgetQueryContentEvent querySelectedTextEvent(true, eQuerySelectedText,
                                                 mWidget);
  QueryContentOptions options;
  options.mNeedsToFlushLayout = false;
  querySelectedTextEvent.InitForQuerySelectedText(SelectionType::eNormal,
                                                  options);
  ContentEventHandler handler(GetPresContext());
  handler.OnQuerySelectedText(&querySelectedTextEvent);
  if (NS_WARN_IF(querySelectedTextEvent.Failed()) ||
      NS_WARN_IF(querySelectedTextEvent.mReply->mContentsRoot !=
                 mRootElement)) {
    return false;
  }

  mFocusedWidget = querySelectedTextEvent.mReply->mFocusedWidget;
  mSelectionData.Assign(querySelectedTextEvent);

  
  

  MOZ_LOG_FMT(sIMECOLog, LogLevel::Debug,
              "{} UpdateSelectionCache(), mSelectionData={}",
              static_cast<void*>(this), mSelectionData);

  return true;
}

void IMEContentObserver::PostLayoutChangeNotification(
    Immediately aImmediately) {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p PostPositionChangeNotification(aImmediately=%s)", this,
           YesOrNo(static_cast<bool>(aImmediately))));

  
  
  if (aImmediately == Immediately::Yes) {
    mTicksUntilNotifyIMEOfLayoutChange = 1u;
    return;
  }

  
  
  
  if (!mTicksUntilNotifyIMEOfLayoutChange) {
    mTicksUntilNotifyIMEOfLayoutChange = static_cast<
        uint8_t>(std::min<uint32_t>(
        StaticPrefs::
            intl_ime_content_observer_notifications_position_change_ticks_after_scrolling(),
        UINT8_MAX));
  }
}

void IMEContentObserver::PostCompositionEventHandledNotification() {
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p PostCompositionEventHandledNotification()", this));

  mNeedsToNotifyIMEOfCompositionEventHandled = true;
}

bool IMEContentObserver::IsReflowLocked() const {
  nsPresContext* presContext = GetPresContext();
  if (NS_WARN_IF(!presContext)) {
    return false;
  }
  PresShell* presShell = presContext->GetPresShell();
  if (NS_WARN_IF(!presShell)) {
    return false;
  }
  
  
  
  return presShell->IsReflowLocked();
}

bool IMEContentObserver::IsSafeToNotifyIME() const {
  
  
  if (!mWidget) {
    MOZ_LOG(sIMECOLog, LogLevel::Debug,
            ("0x%p   IsSafeToNotifyIME(), it's not safe because of no widget",
             this));
    return false;
  }

  
  if (mSuppressNotifications) {
    MOZ_LOG(sIMECOLog, LogLevel::Debug,
            ("0x%p   IsSafeToNotifyIME(), it's not safe because of no widget",
             this));
    return false;
  }

  if (!mESM || NS_WARN_IF(!GetPresContext())) {
    MOZ_LOG(sIMECOLog, LogLevel::Debug,
            ("0x%p   IsSafeToNotifyIME(), it's not safe because of no "
             "EventStateManager and/or PresContext",
             this));
    return false;
  }

  
  
  if (IsReflowLocked()) {
    MOZ_LOG(
        sIMECOLog, LogLevel::Debug,
        ("0x%p   IsSafeToNotifyIME(), it's not safe because of reflow locked",
         this));
    return false;
  }

  
  if (EditorIsHandlingEditSubAction()) {
    MOZ_LOG(sIMECOLog, LogLevel::Debug,
            ("0x%p   IsSafeToNotifyIME(), it's not safe because of focused "
             "editor handling somethings",
             this));
    return false;
  }

  return true;
}

void IMEContentObserver::FlushMergeableNotifications() {
  if (!IsSafeToNotifyIME()) {
    
    MOZ_LOG(sIMECOLog, LogLevel::Warning,
            ("0x%p   FlushMergeableNotifications(), Warning, do nothing due to "
             "unsafe to notify IME",
             this));
    return;
  }

  
  
  
  

  if (mQueuedSender) {
    
    MOZ_LOG(sIMECOLog, LogLevel::Warning,
            ("0x%p   FlushMergeableNotifications(), Warning, do nothing due to "
             "already flushing pending notifications",
             this));
    return;
  }

  
  
  if (mNeedsToNotifyIMEOfTextChange && !NeedsTextChangeNotification()) {
    CancelNotifyingIMEOfTextChange();
  }
  if (mTicksUntilNotifyIMEOfLayoutChange && !NeedsLayoutChangeNotification()) {
    CancelNotifyingIMEOfLayoutChange();
  }

  if (!HasPendingNotifications()) {
    MOZ_LOG(sIMECOLog, LogLevel::Warning,
            ("0x%p   FlushMergeableNotifications(), Warning, due to no pending "
             "notifications",
             this));
    return;
  }

  
  

  MOZ_LOG(
      sIMECOLog, LogLevel::Info,
      ("0x%p FlushMergeableNotifications(), creating IMENotificationSender...",
       this));

  
  
  
  
  
  mQueuedSender = new IMENotificationSender(this);
  mQueuedSender->Dispatch(*this);
  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p   FlushMergeableNotifications(), finished", this));
}

void IMEContentObserver::TryToFlushPendingNotifications(bool aAllowAsync) {
  
  
  
  if (mSendingNotification != NOTIFY_IME_OF_NOTHING) {
    return;
  }

  
  
  if (mQueuedSender && XRE_IsContentProcess() && aAllowAsync) {
    return;
  }

  if (!mQueuedSender) {
    
    
    
    
    
    
    if (!HasPendingNotifications()) {
      return;
    }
    mQueuedSender = new IMENotificationSender(this);
  }

  MOZ_LOG(sIMECOLog, LogLevel::Debug,
          ("0x%p TryToFlushPendingNotifications(), performing queued "
           "IMENotificationSender forcibly",
           this));
  RefPtr<IMENotificationSender> queuedSender = mQueuedSender;
  queuedSender->RunSync();
}





bool IMEContentObserver::AChangeEvent::CanNotifyIME(
    IMEContentObserver& aObserver, ChangeEventType aChangeEventType) const {
  const LogLevel debugOrVerbose =
      aChangeEventType ==
              ChangeEventType::eChangeEventType_ContentLayoutChangeOnly
          ? LogLevel::Verbose
          : LogLevel::Debug;

  if (aChangeEventType == eChangeEventType_CompositionEventHandled) {
    if (aObserver.mWidget) [[likely]] {
      return true;
    }
    MOZ_LOG_FMT(sIMECOLog, debugOrVerbose,
                "{}   AChangeEvent::CanNotifyIME(), Cannot notify IME of "
                "composition event handled because of no widget",
                static_cast<const void*>(this));
    return false;
  }
  
  if (aObserver.GetState() == eState_NotObserving) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, debugOrVerbose,
                "{}   AChangeEvent::CanNotifyIME(), Cannot notify IME because "
                "of not observing",
                static_cast<const void*>(this));
    return false;
  }
  
  if (aChangeEventType == eChangeEventType_Focus) {
    if (!aObserver.mIMEHasFocus) [[likely]] {
      return true;
    }
    MOZ_LOG_FMT(sIMECOLog, debugOrVerbose,
                "{}   AChangeEvent::CanNotifyIME(), Cannot notify IME of focus "
                "change because of already focused",
                static_cast<const void*>(this));
    NS_WARNING("IME already has focus");
    return false;
  }
  
  if (!aObserver.mIMEHasFocus) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, debugOrVerbose,
                "{}   AChangeEvent::CanNotifyIME(), Cannot notify IME because "
                "of not focused",
                static_cast<const void*>(this));
    return false;
  }

  
  MOZ_ASSERT(aObserver.mWidget);

  return true;
}

bool IMEContentObserver::AChangeEvent::IsSafeToNotifyIME(
    IMEContentObserver& aObserver, ChangeEventType aChangeEventType) const {
  const LogLevel warningOrVerbose =
      aChangeEventType ==
              ChangeEventType::eChangeEventType_ContentLayoutChangeOnly
          ? LogLevel::Verbose
          : LogLevel::Warning;

  if (NS_WARN_IF(!nsContentUtils::IsSafeToRunScript())) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, warningOrVerbose,
                "{}   AChangeEvent::IsSafeToNotifyIME(), Warning, Cannot "
                "notify IME because of not safe to run script",
                static_cast<const void*>(this));
    return false;
  }

  
  
  if (aObserver.mSendingNotification != NOTIFY_IME_OF_NOTHING) [[unlikely]] {
    MOZ_LOG_FMT(
        sIMECOLog, warningOrVerbose,
        "{}   AChangeEvent::IsSafeToNotifyIME(), Warning, Cannot notify IME "
        "because of the observer sending another notification",
        static_cast<const void*>(this));
    return false;
  }
  const State state = aObserver.GetState();
  if (aChangeEventType == eChangeEventType_Focus) {
    if (NS_WARN_IF(state != eState_Initializing && state != eState_Observing))
        [[unlikely]] {
      MOZ_LOG_FMT(sIMECOLog, warningOrVerbose,
                  "{}   AChangeEvent::IsSafeToNotifyIME(), Warning, Cannot "
                  "notify IME of focus because of not observing",
                  static_cast<const void*>(this));
      return false;
    }
  } else if (aChangeEventType == eChangeEventType_CompositionEventHandled) {
    
  } else if (state != eState_Observing) [[unlikely]] {
    MOZ_LOG_FMT(
        sIMECOLog, warningOrVerbose,
        "{}   AChangeEvent::IsSafeToNotifyIME(), Warning, Cannot notify "
        "IME because of not observing",
        static_cast<const void*>(this));
    return false;
  }
  return aObserver.IsSafeToNotifyIME();
}

auto IMEContentObserver::AChangeEvent::FlushPendingNotificationsOfDocument(
    IMEContentObserver& aObserver, ChangeEventType aChangeEventType)
    -> PreSendingNotificationState {
  MOZ_ASSERT(CanNotifyIME(aObserver, aChangeEventType));
  MOZ_ASSERT(IsSafeToNotifyIME(aObserver, aChangeEventType));

  const LogLevel warningOrVerbose =
      aChangeEventType ==
              ChangeEventType::eChangeEventType_ContentLayoutChangeOnly
          ? LogLevel::Verbose
          : LogLevel::Warning;

  const RefPtr<Document> document =
      aObserver.mRootEditableNodeOrTextControlElement
          ? aObserver.mRootEditableNodeOrTextControlElement->OwnerDoc()
          : nullptr;
  if (!document) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, warningOrVerbose,
                "{}   AChangeEvent::FlushPendingNotificationsOfDocument("
                "aChangeEventType={}), failed to flush pending notifications "
                "due to no document",
                static_cast<void*>(this), aChangeEventType);
    return PreSendingNotificationState::Abort;
  }

  document->FlushPendingNotifications(FlushType::Layout);

  if (!CanNotifyIME(aObserver, aChangeEventType)) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, warningOrVerbose,
                "{}   AChangeEvent::FlushPendingNotificationsOfDocument("
                "aChangeEventType={}), flushing pending notifications caused "
                "IMEContentObserver not available",
                static_cast<void*>(this), aChangeEventType);
    return PreSendingNotificationState::Abort;
  }
  if (!IsSafeToNotifyIME(aObserver, aChangeEventType)) {
    MOZ_LOG_FMT(sIMECOLog, warningOrVerbose,
                "{}   AChangeEvent::FlushPendingNotificationsOfDocument("
                "aChangeEventType={}), flushing pending notifications caused "
                "not safe to send notifications",
                static_cast<void*>(this), aChangeEventType);
    return PreSendingNotificationState::SendLater;
  }
  return PreSendingNotificationState::Send;
}





void IMEContentObserver::IMENotificationSender::Dispatch(
    IMEContentObserver& aObserver) {
  
  MOZ_ASSERT(!mIsEnqueued);
  if (mIsEnqueued) [[unlikely]] {
    return;
  }
  if (XRE_IsContentProcess() && aObserver.mDocShell) {
    if (const RefPtr<nsPresContext> presContext =
            aObserver.mDocShell->GetPresContext()) {
      if (nsRefreshDriver* const refreshDriver = presContext->RefreshDriver()) {
        refreshDriver->AddEarlyRunner(this);
        mIsEnqueued = true;
        return;
      }
    }
  }
  mIsEnqueued = NS_SUCCEEDED(NS_DispatchToCurrentThread(this));
}


bool IMEContentObserver::IMENotificationSender::AllowToNotifyIMEOfLayoutChange(
    const IMEContentObserver& aObserver) {
  return aObserver.mNeedsToNotifyIMEOfTextChange ||
         aObserver.mNeedsToNotifyIMEOfSelectionChange ||
         aObserver.mNeedsToNotifyIMEOfCompositionEventHandled ||
         aObserver.mTicksUntilNotifyIMEOfLayoutChange == 1;
}


auto IMEContentObserver::IMENotificationSender::ComputeContentChangeEventTypes(
    const IMEContentObserver& aObserver) -> ContentChangeEventTypes {
  ContentChangeEventTypes types;
  if (aObserver.mNeedsToNotifyIMEOfTextChange) {
    types += ContentChangeEventType::Text;
  }
  if (aObserver.mNeedsToNotifyIMEOfSelectionChange) {
    types += ContentChangeEventType::Selection;
  }
  
  
  
  
  
  if (aObserver.mTicksUntilNotifyIMEOfLayoutChange &&
      AllowToNotifyIMEOfLayoutChange(aObserver)) {
    types += ContentChangeEventType::Layout;
  }
  return types;
}

nsresult IMEContentObserver::IMENotificationSender::RunInternal(
    bool aCalledAsync) {
  if (aCalledAsync) {
    MOZ_ASSERT(mIsEnqueued);
    mIsEnqueued = false;
  }

  if (NS_WARN_IF(mIsRunning)) {
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Error,
                "{} IMENotificationSender::RunInternal(aCalledAsync={}), "
                "FAILED, due to called recursively",
                static_cast<void*>(this), aCalledAsync);
    return NS_OK;
  }

  RefPtr<IMEContentObserver> observer = GetObserver();
  if (!observer) {
    return NS_OK;
  }

  
  if (observer->mQueuedSender != this) {
    return NS_OK;
  }

  mIsRunning = true;
  const auto ensureCleanedUp = MakeScopeExit([&]() {
    mIsRunning = false;
    if (!observer->HasPendingNotifications()) [[likely]] {
      if (observer->mQueuedSender == this) [[likely]] {
        observer->mQueuedSender = nullptr;
      }
      return;
    }
    if (observer->GetState() == eState_StoppedObserving) {
      MOZ_LOG_FMT(
          sIMECOLog, LogLevel::Debug,
          "{} IMENotificationSender::RunInternal(aCalledAsync={}), waiting "
          "IMENotificationSender to be reinitialized",
          static_cast<void*>(this), aCalledAsync);
      if (observer->mQueuedSender == this) [[likely]] {
        observer->mQueuedSender = nullptr;
      }
      return;
    }
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Debug,
                "{} IMENotificationSender::RunInternal(aCalledAsync={}), "
                "retrying to send notifications with {} "
                "IMENotificationSender later, aObserver={{ mQueuedSender={}, "
                "mNeedsToNotifyIMEOfTextChange={}, "
                "mNeedsToNotifyIMEOfSelectionChange={}, "
                "mTicksUntilNotifyIMEOfLayoutChange={}, "
                "mNeedsToNotifyIMEOfCompositionEventHandled={} }}",
                static_cast<void*>(this), aCalledAsync,
                observer->mQueuedSender == this ? "this" : "another",
                static_cast<void*>(observer->mQueuedSender),
                observer->mNeedsToNotifyIMEOfTextChange,
                observer->mNeedsToNotifyIMEOfSelectionChange,
                observer->mTicksUntilNotifyIMEOfLayoutChange,
                observer->mNeedsToNotifyIMEOfCompositionEventHandled);
    if (observer->mQueuedSender != this) [[unlikely]] {
      observer->mQueuedSender = new IMENotificationSender(observer);
    }
    if (!observer->mQueuedSender->mIsEnqueued) {
      observer->mQueuedSender->Dispatch(*observer);
    }
  });

  
  

  if (observer->mNeedsToNotifyIMEOfFocusSet) {
    SendFocusSet(*observer);
    return NS_OK;
  }

  const bool allowToNotifyIMEOfPositionChange =
      AllowToNotifyIMEOfLayoutChange(*observer);

  MaybeSendContentChange(*observer);
  if (observer->mQueuedSender != this) {
    return NS_OK;
  }

  
  
  
  if (!allowToNotifyIMEOfPositionChange &&
      observer->NeedsLayoutChangeNotification()) {
    observer->mTicksUntilNotifyIMEOfLayoutChange--;
    return NS_OK;
  }

  
  
  
  if (observer->mNeedsToNotifyIMEOfCompositionEventHandled &&
      !observer->HasPendingContentChangeNotification()) {
    SendCompositionEventHandled(*observer);
    if (observer->mQueuedSender != this) {
      return NS_OK;
    }
  }

  return NS_OK;
}

void IMEContentObserver::IMENotificationSender::SendFocusSet(
    IMEContentObserver& aObserver) {
  MOZ_ASSERT(aObserver.mNeedsToNotifyIMEOfFocusSet);

  if (!CanNotifyIME(aObserver, eChangeEventType_Focus)) [[unlikely]] {
    
    
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                "{}   IMENotificationSender::SendFocusSet(), Warning, does not "
                "send notification due to impossible to notify IME of focus",
                static_cast<void*>(this));
    
    
    
    aObserver.ClearNotifyingIMEOfFocusSet();
    return;
  }

  if (!IsSafeToNotifyIME(aObserver, eChangeEventType_Focus)) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                "{}   IMENotificationSender::SendFocusSet(), Warning, does not "
                "send notification due to unsafe",
                static_cast<void*>(this));
    
    
    
    return;
  }

  
  
  
  
  
  switch (
      FlushPendingNotificationsOfDocument(aObserver, eChangeEventType_Focus)) {
    case PreSendingNotificationState::Abort:
      MOZ_LOG_FMT(
          sIMECOLog, LogLevel::Warning,
          "{}   IMENotificationSender::SendFocusSet(), Warning, flushing "
          "pending notifications of the document caused that it's "
          "impossible to notify IME of focus anymore",
          static_cast<void*>(this));
      aObserver.ClearNotifyingIMEOfFocusSet();
      return;
    case PreSendingNotificationState::SendLater:
      MOZ_LOG_FMT(
          sIMECOLog, LogLevel::Warning,
          "{}   IMENotificationSender::SendFocusSet(), Warning, flushing "
          "pending notifications of the document caused that it's not safe to "
          "notify IME of focus right now",
          static_cast<void*>(this));
      return;
    case PreSendingNotificationState::Send:
      break;
  }

  aObserver.UpdateSelectionCache();

  MOZ_LOG_FMT(sIMECOLog, LogLevel::Info,
              "{} IMENotificationSender::SendFocusSet(), sending "
              "NOTIFY_IME_OF_FOCUS...",
              static_cast<void*>(this));

  if (!aObserver.mNeedsToNotifyIMEOfFocusSet) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                "{} IMENotificationSender::SendFocusSet(), Warning, the "
                "observer canceled notifying IME of focus change, aObserver={{ "
                "mQueuedSender={}, mNeedsToNotifyIMEOfTextChange={}, "
                "mNeedsToNotifyIMEOfSelectionChange={}, "
                "mTicksUntilNotifyIMEOfLayoutChange={}, "
                "mNeedsToNotifyIMEOfCompositionEventHandled={} }}",
                static_cast<void*>(this),
                static_cast<void*>(aObserver.mQueuedSender),
                aObserver.mNeedsToNotifyIMEOfTextChange,
                aObserver.mNeedsToNotifyIMEOfSelectionChange,
                aObserver.mTicksUntilNotifyIMEOfLayoutChange,
                aObserver.mNeedsToNotifyIMEOfCompositionEventHandled);
    return;
  }

  
  
  
  
  
  aObserver.ClearPendingNotifications();
  
  aObserver.mIMEHasFocus = true;

  MOZ_RELEASE_ASSERT(aObserver.mSendingNotification == NOTIFY_IME_OF_NOTHING);
  aObserver.mSendingNotification = NOTIFY_IME_OF_FOCUS;
  IMEStateManager::NotifyIME(IMENotification(NOTIFY_IME_OF_FOCUS),
                             aObserver.mWidget);
  aObserver.mSendingNotification = NOTIFY_IME_OF_NOTHING;

  
  
  
  
  aObserver.OnIMEReceivedFocus(*this);

  MOZ_LOG_FMT(
      sIMECOLog, LogLevel::Debug,
      "{}   IMENotificationSender::SendFocusSet(), sent NOTIFY_IME_OF_FOCUS, "
      "aObserver={{ mQueuedSender={}, mNeedsToNotifyIMEOfTextChange={}, "
      "mNeedsToNotifyIMEOfSelectionChange={}, "
      "mTicksUntilNotifyIMEOfLayoutChange={}, "
      "mNeedsToNotifyIMEOfCompositionEventHandled={} }}",
      static_cast<void*>(this), static_cast<void*>(aObserver.mQueuedSender),
      aObserver.mNeedsToNotifyIMEOfTextChange,
      aObserver.mNeedsToNotifyIMEOfSelectionChange,
      aObserver.mTicksUntilNotifyIMEOfLayoutChange,
      aObserver.mNeedsToNotifyIMEOfCompositionEventHandled);
}

void IMEContentObserver::IMENotificationSender::MaybeSendContentChange(
    IMEContentObserver& aObserver) {
  ContentChangeEventTypes contentChangedTypes =
      ComputeContentChangeEventTypes(aObserver);
  if (contentChangedTypes.isEmpty()) {
    return;
  }

  const auto GetChangeEventType =
      [&](ContentChangeEventTypes& aContentChangeEventTypes) {
        return aContentChangeEventTypes.size() == 1 &&
                       aContentChangeEventTypes.contains(
                           ContentChangeEventType::Layout)
                   ? eChangeEventType_ContentLayoutChangeOnly
                   : eChangeEventType_Content;
      };

  ChangeEventType changeEventType = GetChangeEventType(contentChangedTypes);
  if (!CanNotifyIME(aObserver, changeEventType)) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                "{}   IMENotificationSender::MaybeSendContentChange(), "
                "Warning, does not send notification due to impossible to "
                "notify IME of content change",
                static_cast<void*>(this));
    aObserver.ClearNotifyingIMEOfContentChange();
    return;
  }

  if (!IsSafeToNotifyIME(aObserver, changeEventType)) [[unlikely]] {
    MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                "{}   IMENotificationSender::MaybeSendContentChange(), "
                "Warning, does not send notification due to unsafe",
                static_cast<void*>(this));
    
    
    
    return;
  }

  switch (FlushPendingNotificationsOfDocument(aObserver, changeEventType)) {
    case PreSendingNotificationState::Abort:
      MOZ_LOG_FMT(
          sIMECOLog, LogLevel::Warning,
          "{}   IMENotificationSender::MaybeSendContentChange(), Warning, "
          "flushing pending notifications of the document caused that it's "
          "impossible to notify IME of content-change anymore",
          static_cast<void*>(this));
      aObserver.ClearNotifyingIMEOfContentChange();
      return;
    case PreSendingNotificationState::SendLater:
      MOZ_LOG_FMT(
          sIMECOLog, LogLevel::Warning,
          "{}   IMENotificationSender::MaybeSendContentChange(), Warning, "
          "flushing pending notifications of the document caused that it's not "
          "safe to notify IME of content-change right now",
          static_cast<void*>(this));
      return;
    case PreSendingNotificationState::Send:
      break;
  }

  if (!aObserver.HasPendingContentChangeNotification()) {
    MOZ_LOG_FMT(
        sIMECOLog, LogLevel::Warning,
        "{} IMENotificationSender::MaybeSendContentChange(), Warning, the "
        "observer canceled notifying IME of content change, aObserver={{ "
        "mQueuedSender={}, mNeedsToNotifyIMEOfTextChange={}, "
        "mNeedsToNotifyIMEOfSelectionChange={}, "
        "mTicksUntilNotifyIMEOfLayoutChange={}, "
        "mNeedsToNotifyIMEOfCompositionEventHandled={} }}",
        static_cast<void*>(this), static_cast<void*>(aObserver.mQueuedSender),
        aObserver.mNeedsToNotifyIMEOfTextChange,
        aObserver.mNeedsToNotifyIMEOfSelectionChange,
        aObserver.mTicksUntilNotifyIMEOfLayoutChange,
        aObserver.mNeedsToNotifyIMEOfCompositionEventHandled);
    return;
  }
  
  
  
  
  
  if (contentChangedTypes.contains(ContentChangeEventType::Layout)) {
    contentChangedTypes = {ContentChangeEventType::Layout};
  } else {
    contentChangedTypes.clear();
  }
  contentChangedTypes += ComputeContentChangeEventTypes(aObserver);
  changeEventType = GetChangeEventType(contentChangedTypes);

  IMENotification notification(NOTIFY_IME_OF_CONTENT_CHANGE);
  if (contentChangedTypes.contains(ContentChangeEventType::Selection)) {
    SelectionChangeData lastSelChangeData(aObserver.mSelectionData);
    if (NS_WARN_IF(!aObserver.UpdateSelectionCache())) [[unlikely]] {
      MOZ_LOG_FMT(sIMECOLog, LogLevel::Error,
                  "{}   IMENotificationSender::MaybeSendContentChange(), "
                  "FAILED, due to UpdateSelectionCache() failure",
                  static_cast<void*>(this));
      aObserver.ClearNotifyingIMEOfSelectionChange();
      return;
    }

    
    
    const SelectionChangeData& newSelChangeData = aObserver.mSelectionData;
    if (lastSelChangeData.IsInitialized() &&
        lastSelChangeData.EqualsRangeAndDirectionAndWritingMode(
            newSelChangeData)) {
      if (contentChangedTypes.size() == 1) {
        MOZ_LOG_FMT(
            sIMECOLog, LogLevel::Debug,
            "{} IMENotificationSender::MaybeSendContentChange(), not notifying "
            "IME of NOTIFY_IME_OF_CONTENT_CHANGE due to not changed actually",
            static_cast<void*>(this));
        aObserver.ClearNotifyingIMEOfSelectionChange();
        return;
      }
    } else {
      notification.mSelectionChangeData = Some(aObserver.mSelectionData);
    }
  }

  if (contentChangedTypes.contains(ContentChangeEventType::Text)) {
    aObserver.FlushPendingTextChange();
    if (NS_WARN_IF(!aObserver.mTextChangeData.IsValid())) [[unlikely]] {
      MOZ_LOG_FMT(sIMECOLog, LogLevel::Warning,
                  "{}   IMENotificationSender::MaybeSendContentChange(), "
                  "Warning, due to failing to compute the pending text change, "
                  "canceling sending a text change notification",
                  static_cast<void*>(this));
      aObserver.ClearNotifyingIMEOfTextChange();
      if (contentChangedTypes.size() == 1) {
        return;
      }
    } else {
      notification.mTextChangeData = Some(aObserver.mTextChangeData);
    }
  }

  notification.mLayoutChanged =
      contentChangedTypes.contains(ContentChangeEventType::Layout);

  aObserver.ClearNotifyingIMEOfContentChange();

  if (notification.mTextChangeData.isNothing() &&
      notification.mSelectionChangeData.isNothing() &&
      !notification.mLayoutChanged) [[unlikely]] {
    MOZ_LOG_FMT(
        sIMECOLog, LogLevel::Debug,
        "{}   IMENotificationSender::MaybeSendContentChange(), stopped "
        "notifying IME of NOTIFY_IME_OF_CONTENT_CHANGE due to no change data",
        static_cast<void*>(this));
    return;
  }

  MOZ_LOG_FMT(
      sIMECOLog, LogLevel::Info,
      "{} IMENotificationSender::MaybeSendContentChange(), sending "
      "NOTIFY_IME_OF_CONTENT_CHANGE... notification={{ mTextChangeData={}, "
      "mSelectionChangeData={}, mLayoutChanged={} }}",
      static_cast<void*>(this), notification.mTextChangeData,
      notification.mSelectionChangeData, notification.mLayoutChanged);

  MOZ_RELEASE_ASSERT(aObserver.mSendingNotification == NOTIFY_IME_OF_NOTHING);
  aObserver.mSendingNotification = NOTIFY_IME_OF_CONTENT_CHANGE;
  IMEStateManager::NotifyIME(notification, aObserver.mWidget);
  aObserver.mSendingNotification = NOTIFY_IME_OF_NOTHING;

  MOZ_LOG_FMT(sIMECOLog, LogLevel::Debug,
              "{}   IMENotificationSender::MaybeSendContentChange(), sent "
              "NOTIFY_IME_OF_CONTENT_CHANGE, aObserver={{ mQueuedSender={}, "
              "mNeedsToNotifyIMEOfTextChange={}, "
              "mNeedsToNotifyIMEOfSelectionChange={}, "
              "mTicksUntilNotifyIMEOfLayoutChange={}, "
              "mNeedsToNotifyIMEOfCompositionEventHandled={} }}",
              static_cast<void*>(this),
              static_cast<void*>(aObserver.mQueuedSender),
              aObserver.mNeedsToNotifyIMEOfTextChange,
              aObserver.mNeedsToNotifyIMEOfSelectionChange,
              aObserver.mTicksUntilNotifyIMEOfLayoutChange,
              aObserver.mNeedsToNotifyIMEOfCompositionEventHandled);
}

void IMEContentObserver::IMENotificationSender::SendCompositionEventHandled(
    IMEContentObserver& aObserver) {
  MOZ_ASSERT(aObserver.mNeedsToNotifyIMEOfCompositionEventHandled);

  if (!CanNotifyIME(aObserver, eChangeEventType_CompositionEventHandled))
      [[unlikely]] {
    MOZ_LOG_FMT(
        sIMECOLog, LogLevel::Warning,
        "{}   IMENotificationSender::SendCompositionEventHandled(), "
        "Warning, does not send notification due to impossible to notify "
        "IME of composition event handled",
        static_cast<void*>(this));
    aObserver.ClearNotifyingIMEOfCompositionEventHandled();
    return;
  }

  if (!IsSafeToNotifyIME(aObserver, eChangeEventType_CompositionEventHandled))
      [[unlikely]] {
    MOZ_LOG_FMT(
        sIMECOLog, LogLevel::Warning,
        "{}   IMENotificationSender::SendCompositionEventHandled(), "
        "Warning, does not send notification due to unsafe, retrying to "
        "send NOTIFY_IME_OF_COMPOSITION_EVENT_HANDLED...",
        static_cast<void*>(this));
    
    
    
    return;
  }

  
  
  
  
  

  MOZ_LOG_FMT(
      sIMECOLog, LogLevel::Info,
      "{} IMENotificationSender::SendCompositionEventHandled(), sending "
      "NOTIFY_IME_OF_COMPOSITION_EVENT_HANDLED...",
      static_cast<void*>(this));

  aObserver.ClearNotifyingIMEOfCompositionEventHandled();

  MOZ_RELEASE_ASSERT(aObserver.mSendingNotification == NOTIFY_IME_OF_NOTHING);
  aObserver.mSendingNotification = NOTIFY_IME_OF_COMPOSITION_EVENT_HANDLED;
  IMEStateManager::NotifyIME(
      IMENotification(NOTIFY_IME_OF_COMPOSITION_EVENT_HANDLED),
      aObserver.mWidget);
  aObserver.mSendingNotification = NOTIFY_IME_OF_NOTHING;

  MOZ_LOG_FMT(sIMECOLog, LogLevel::Debug,
              "{}   IMENotificationSender::SendCompositionEventHandled(), sent "
              "NOTIFY_IME_OF_COMPOSITION_EVENT_HANDLED, aObserver={{ "
              "mQueuedSender={}, mNeedsToNotifyIMEOfTextChange={}, "
              "mNeedsToNotifyIMEOfSelectionChange={}, "
              "mTicksUntilNotifyIMEOfLayoutChange={}, "
              "mNeedsToNotifyIMEOfCompositionEventHandled={} }}",
              static_cast<void*>(this),
              static_cast<void*>(aObserver.mQueuedSender),
              aObserver.mNeedsToNotifyIMEOfTextChange,
              aObserver.mNeedsToNotifyIMEOfSelectionChange,
              aObserver.mTicksUntilNotifyIMEOfLayoutChange,
              aObserver.mNeedsToNotifyIMEOfCompositionEventHandled);
}





NS_IMPL_CYCLE_COLLECTION_CLASS(IMEContentObserver::DocumentObserver)

NS_IMPL_CYCLE_COLLECTION_UNLINK_BEGIN(IMEContentObserver::DocumentObserver)
  
  tmp->StopObserving();
NS_IMPL_CYCLE_COLLECTION_UNLINK_END

NS_IMPL_CYCLE_COLLECTION_TRAVERSE_BEGIN(IMEContentObserver::DocumentObserver)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mIMEContentObserver)
  NS_IMPL_CYCLE_COLLECTION_TRAVERSE(mDocument)
NS_IMPL_CYCLE_COLLECTION_TRAVERSE_END

NS_INTERFACE_MAP_BEGIN_CYCLE_COLLECTION(IMEContentObserver::DocumentObserver)
  NS_INTERFACE_MAP_ENTRY(nsIDocumentObserver)
  NS_INTERFACE_MAP_ENTRY(nsIMutationObserver)
  NS_INTERFACE_MAP_ENTRY(nsISupports)
NS_INTERFACE_MAP_END

NS_IMPL_CYCLE_COLLECTING_ADDREF(IMEContentObserver::DocumentObserver)
NS_IMPL_CYCLE_COLLECTING_RELEASE(IMEContentObserver::DocumentObserver)

void IMEContentObserver::DocumentObserver::Observe(Document* aDocument) {
  MOZ_ASSERT(aDocument);

  
  
  RefPtr<Document> newDocument = aDocument;

  StopObserving();

  mDocument = std::move(newDocument);
  mDocument->AddObserver(this);
}

void IMEContentObserver::DocumentObserver::StopObserving() {
  if (!IsObserving()) {
    return;
  }

  
  RefPtr<IMEContentObserver> observer = std::move(mIMEContentObserver);

  
  RefPtr<Document> document = std::move(mDocument);
  document->RemoveObserver(this);

  
  
  for (; IsUpdating(); --mDocumentUpdating) {
    
    
    
    
    observer->EndDocumentUpdate();
  }
}

void IMEContentObserver::DocumentObserver::Destroy() {
  StopObserving();
  mIMEContentObserver = nullptr;
}

void IMEContentObserver::DocumentObserver::BeginUpdate(Document* aDocument) {
  if (NS_WARN_IF(Destroyed()) || NS_WARN_IF(!IsObserving())) {
    return;
  }
  mIMEContentObserver->BeginDocumentUpdate();
  mDocumentUpdating++;
}

void IMEContentObserver::DocumentObserver::EndUpdate(Document* aDocument) {
  if (NS_WARN_IF(Destroyed()) || NS_WARN_IF(!IsObserving()) ||
      NS_WARN_IF(!IsUpdating())) {
    return;
  }
  mDocumentUpdating--;
  mIMEContentObserver->EndDocumentUpdate();
}





RawRangeBoundary IMEContentObserver::PendingTextChange::Point::AsRaw() const {
  MOZ_ASSERT(IsSet());
  if (mContainer->IsText()) {
    return RawRangeBoundary(mContainer.get(), mOffset,
                            RangeBoundarySetBy::Offset);
  }
  return RawRangeBoundary(mContainer.get(), mRef.get());
}

void IMEContentObserver::PendingTextChange::Point::Set(
    const RawRangeBoundary& aPoint) {
  MOZ_ASSERT(aPoint.IsSet());
  mContainer = aPoint.GetContainer();
  if (mContainer->IsText()) {
    mRef = nullptr;
    mOffset = aPoint.ValidOrInvalidOffset();
    return;
  }
  mRef = aPoint.Ref();
  mOffset = 0;
}

Maybe<int32_t> IMEContentObserver::PendingTextChange::Point::Compare(
    const RawRangeBoundary& aPoint, const Element& aRootElement) const {
  MOZ_ASSERT(IsSet());
  MOZ_ASSERT(aPoint.IsSet());
  
  
  if (aPoint.GetContainer() == mContainer) {
    if (mContainer->IsText()) {
      const uint32_t offset = aPoint.ValidOrInvalidOffset();
      return Some(offset < mOffset ? -1 : (offset > mOffset ? 1 : 0));
    }
    if (aPoint.Ref() == mRef) {
      return Some(0);
    }
  }
  return nsContentUtils::ComparePoints<TreeKind::DOM>(aPoint, AsRaw(), nullptr,
                                                      &aRootElement);
}

bool IMEContentObserver::PendingTextChange::Point::IsValidIn(
    const Element& aRootElement) const {
  if (!mContainer || !mContainer->IsInclusiveDescendantOf(&aRootElement)) {
    return false;
  }
  if (const Text* const text = Text::FromNode(mContainer.get())) {
    return mOffset <= text->TextDataLength();
  }
  return !mRef || mRef->GetParentNode() == mContainer;
}

void IMEContentObserver::PendingTextChange::SetToAllContentOf(
    Element& aRootElement) {
  mStart.Set(
      RawRangeBoundary(&aRootElement, static_cast<nsIContent*>(nullptr)));
  mEnd.Set(RawRangeBoundary(&aRootElement, aRootElement.GetLastChild()));
}

void IMEContentObserver::PendingTextChange::Point::ContentWillBeRemoved(
    const nsIContent& aContent, const Element& aRootElement) {
  if (mRef == &aContent) {
    mRef = aContent.GetPreviousSibling();
    return;
  }
  if (mContainer != &aContent && !aContent.HasChildren()) {
    return;
  }
  for (const nsINode* node = mContainer; node && node != &aRootElement;
       node = node->GetParentNode()) {
    if (node == &aContent) {
      mContainer = aContent.GetParentNode();
      mRef = aContent.GetPreviousSibling();
      mOffset = 0;
      return;
    }
  }
}

void IMEContentObserver::PendingTextChange::Point::CharacterDataChanged(
    const Text& aText, const CharacterDataChangeInfo& aInfo,
    uint32_t aOffsetIfReplaced) {
  if (mContainer != &aText || mOffset <= aInfo.mChangeStart) {
    return;
  }
  if (mOffset >= aInfo.mChangeEnd) {
    mOffset =
        mOffset - aInfo.mChangeEnd + aInfo.mChangeStart + aInfo.mReplaceLength;
    return;
  }
  mOffset = aOffsetIfReplaced;
}

nsIContent*
IMEContentObserver::PendingTextChange::Point::GetOutermostNonContainerElement(
    const Element& aRootElement) const {
  nsIContent* outermostNonContainerElement = nullptr;
  for (nsINode* node = mContainer; node && node != &aRootElement;
       node = node->GetParentNode()) {
    if (nsHTMLElement::IsNonContainer(*node)) {
      outermostNonContainerElement = node->AsContent();
    }
  }
  return outermostNonContainerElement;
}

void IMEContentObserver::PendingTextChange::ContentWillBeRemoved(
    const nsIContent& aContent, const Element& aRootElement) {
  if (!HasChange()) {
    return;
  }
  mStart.ContentWillBeRemoved(aContent, aRootElement);
  mEnd.ContentWillBeRemoved(aContent, aRootElement);
}

void IMEContentObserver::PendingTextChange::CharacterDataChanged(
    const Text& aText, const CharacterDataChangeInfo& aInfo) {
  if (!HasChange()) {
    return;
  }
  mStart.CharacterDataChanged(aText, aInfo, aInfo.mChangeStart);
  mEnd.CharacterDataChanged(aText, aInfo,
                            aInfo.mChangeStart + aInfo.mReplaceLength);
}

void IMEContentObserver::PendingTextChange::MoveOutOfNonContainerElements(
    const Element& aRootElement) {
  if (nsIContent* const element =
          mStart.GetOutermostNonContainerElement(aRootElement)) {
    mStart.Set(RawRangeBoundary(element->GetParentNode(),
                                element->GetPreviousSibling()));
  }
  if (nsIContent* const element =
          mEnd.GetOutermostNonContainerElement(aRootElement)) {
    mEnd.Set(RawRangeBoundary(element->GetParentNode(), element));
  }
}

Result<std::pair<uint32_t, uint32_t>, nsresult>
IMEContentObserver::PendingTextChange::ComputeStartOffsetAndLength(
    const Element& aRootElement) const {
  const Result<uint32_t, nsresult> startOffsetOrError =
      ContentEventHandler::GetFlatTextLengthInRange(
          RawNodePosition::BeforeFirstContentOf(aRootElement),
          RawNodePosition(mStart.AsRaw()), &aRootElement);
  if (NS_WARN_IF(startOffsetOrError.isErr())) {
    return Err(startOffsetOrError.inspectErr());
  }
  if (mStart == mEnd) {
    return std::make_pair(startOffsetOrError.inspect(), 0u);
  }
  
  
  const Result<uint32_t, nsresult> lengthOrError =
      ContentEventHandler::GetFlatTextLengthInRange(
          RawNodePosition(mStart.AsRaw()), RawNodePosition(mEnd.AsRaw()),
          &aRootElement);
  if (NS_WARN_IF(lengthOrError.isErr())) {
    return Err(lengthOrError.inspectErr());
  }
  uint32_t length = lengthOrError.inspect();
  
  
  if (const Text* const startText = Text::FromNode(mStart.mContainer.get())) {
    const uint32_t lengthBeforeStart =
        ContentEventHandler::GetNativeTextLength(*startText, mStart.mOffset);
    MOZ_ASSERT(length >= lengthBeforeStart);
    length -= std::min(length, lengthBeforeStart);
  }
  return std::make_pair(startOffsetOrError.inspect(), length);
}

void IMEContentObserver::PendingTextChange::MergeCompositionState(
    bool aCausedByComposition, bool aOccurredDuringComposition) {
  mCausedOnlyByComposition = mCausedOnlyByComposition && aCausedByComposition;
  if (aCausedByComposition) {
    return;
  }
  if (aOccurredDuringComposition) {
    mIncludingChangesDuringComposition = true;
    return;
  }
  mIncludingChangesWithoutComposition = true;
  
  
  mIncludingChangesDuringComposition = false;
}

}  
