



#ifndef mozilla_IMEContentObserver_h
#define mozilla_IMEContentObserver_h

#include <utility>

#include "mozilla/Attributes.h"
#include "mozilla/EditorBase.h"
#include "mozilla/RangeBoundary.h"
#include "mozilla/Result.h"
#include "mozilla/dom/Element.h"
#include "mozilla/dom/Selection.h"
#include "mozilla/dom/Text.h"
#include "nsCOMPtr.h"
#include "nsCycleCollectionParticipant.h"
#include "nsIDocShell.h"  
#include "nsIMutationObserver.h"
#include "nsIReflowObserver.h"
#include "nsIScrollObserver.h"
#include "nsIWidget.h"
#include "nsStubDocumentObserver.h"
#include "nsStubMutationObserver.h"
#include "nsThreadUtils.h"
#include "nsWeakReference.h"

class nsIContent;
class nsINode;
class nsPresContext;

namespace mozilla {

class EventStateManager;
class TextComposition;

namespace dom {
class Selection;
}  



class IMEContentObserver final : public nsStubMutationObserver,
                                 public nsIReflowObserver,
                                 public nsIScrollObserver,
                                 public nsSupportsWeakReference {
 public:
  using SelectionChangeData = widget::IMENotification::SelectionChangeData;
  using TextChangeData = widget::IMENotification::TextChangeData;
  using IMENotificationRequest = widget::IMENotificationRequest;
  using IMENotificationRequests = widget::IMENotificationRequests;
  using IMEMessage = widget::IMEMessage;

  IMEContentObserver() = default;

  NS_DECL_CYCLE_COLLECTING_ISUPPORTS_FINAL
  NS_DECL_CYCLE_COLLECTION_CLASS_AMBIGUOUS(IMEContentObserver,
                                           nsIReflowObserver)
  NS_DECL_NSIMUTATIONOBSERVER_CHARACTERDATAWILLCHANGE
  NS_DECL_NSIMUTATIONOBSERVER_CHARACTERDATACHANGED
  NS_DECL_NSIMUTATIONOBSERVER_CONTENTAPPENDED
  NS_DECL_NSIMUTATIONOBSERVER_CONTENTINSERTED
  NS_DECL_NSIMUTATIONOBSERVER_CONTENTREMOVED
  NS_DECL_NSIMUTATIONOBSERVER_PARENTCHAINCHANGED
  NS_DECL_NSIREFLOWOBSERVER

  
  virtual void ScrollPositionChanged() override;

  


  void OnSelectionChange(dom::Selection& aSelection);

  void EditContextTextChanged(uint32_t aRangeStart, uint32_t aRangeEnd,
                              const nsAString& aText);
  void EditContextSelectionChanged();
  void EditContextPositionChanged();

  MOZ_CAN_RUN_SCRIPT bool OnMouseButtonEvent(nsPresContext& aPresContext,
                                             WidgetMouseEvent& aMouseEvent);

  MOZ_CAN_RUN_SCRIPT nsresult
  HandleQueryContentEvent(WidgetQueryContentEvent* aEvent);

  










  MOZ_CAN_RUN_SCRIPT nsresult MaybeHandleSelectionEvent(
      nsPresContext* aPresContext, WidgetSelectionEvent* aEvent);

  











  void Init(nsIWidget& aWidget, nsPresContext& aPresContext,
            dom::Element* aElement, EditorBase& aEditorBase);

  





  void Destroy();

  



  bool Destroyed() const;

  




  void DisconnectFromEventStateManager();

  









  bool MaybeReinitialize(nsIWidget& aWidget, nsPresContext& aPresContext,
                         dom::Element* aElement, EditorBase& aEditorBase);

  






  [[nodiscard]] bool IsObserving(const nsPresContext& aPresContext,
                                 const dom::Element* aElement) const;

  [[nodiscard]] bool IsBeingInitializedFor(const nsPresContext& aPresContext,
                                           const dom::Element* aElement,
                                           const EditorBase& aEditorBase) const;
  bool IsObserving(const TextComposition& aTextComposition) const;
  bool WasInitializedWith(const EditorBase& aEditorBase) const {
    
    
    
    
    
    
    if (!!aEditorBase.ComputeEditContext() != mIsForEditContext) {
      return false;
    }

    return mEditorBase == &aEditorBase;
  }
  bool IsEditorHandlingEventForComposition() const;
  bool IsPreparingTextEditor() const;
  bool KeepAliveDuringDeactive() const {
    return mIMENotificationRequests &&
           mIMENotificationRequests->contains(
               IMENotificationRequest::NotifyDuringInactive);
  }
  [[nodiscard]] bool EditorIsTextEditor() const {
    return mEditorBase && mEditorBase->IsTextEditor();
  }
  nsIWidget* GetWidget() const { return mWidget; }
  void SuppressNotifyingIME();
  void UnsuppressNotifyingIME();
  nsPresContext* GetPresContext() const;
  nsresult GetSelectionAndRoot(dom::Selection** aSelection,
                               dom::Element** aRootElement) const;
  dom::Selection* GetSelection() const;

  





  MOZ_CAN_RUN_SCRIPT_BOUNDARY void TryToFlushPendingNotifications(
      bool aAllowAsync);

  



  void MaybeNotifyCompositionEventHandled(EventMessage);

  





  void OnEditActionHandled();
  void BeforeEditAction();
  void CancelEditAction();

  


  [[nodiscard]] bool IsForDesignMode() const {
    return mRootEditableNodeOrTextControlElement &&
           mRootEditableNodeOrTextControlElement->IsDocument();
  }

  






  dom::Element* GetObservingElement() const {
    return mIsObserving ? mRootElement.get() : nullptr;
  }

  






  dom::Element* GetObservingEditingHostOrTextControlElement() const {
    return mIsTextControl ? GetObservingTextControlElement()
                          : GetObservingElement();
  }

  



  dom::Element* GetObservingTextControlElement() const {
    return mIsObserving && mIsTextControl
               ? dom::Element::FromNodeOrNull(
                     mRootEditableNodeOrTextControlElement)
               : nullptr;
  }

 private:
  ~IMEContentObserver() = default;

  enum State {
    eState_NotObserving,
    eState_Initializing,
    eState_StoppedObserving,
    eState_Observing
  };
  State GetState() const;
  bool InitWithEditor(nsPresContext& aPresContext, dom::Element* aElement,
                      EditorBase& aEditorBase);
  class IMENotificationSender;
  void OnIMEReceivedFocus(const IMENotificationSender&);
  void Clear();

  dom::Element* ComputeRootElement(PresShell* aPresShell) const;

  


  [[nodiscard]] bool IsObservingElement(const nsPresContext& aPresContext,
                                        const dom::Element* aElement) const;

  [[nodiscard]] bool IsReflowLocked() const;
  [[nodiscard]] bool IsSafeToNotifyIME() const;
  [[nodiscard]] bool IsEditorComposing() const;

  
  
  void BeginDocumentUpdate();
  void EndDocumentUpdate();

  

  





  bool IsInDocumentChange() const {
    return mDocumentObserver && mDocumentObserver->IsUpdating();
  }

  [[nodiscard]] bool EditorIsHandlingEditSubAction() const;

  void PostFocusSetNotification();
  void MaybeNotifyIMEOfFocusSet();
  void ClearNotifyingIMEOfFocusSet() { mNeedsToNotifyIMEOfFocusSet = false; }
  void PostTextChangeNotification();
  void MaybeNotifyIMEOfTextChange(const TextChangeData&);
  void CancelNotifyingIMEOfTextChange();
  void ClearNotifyingIMEOfTextChange() {
    mTextChangeData.Clear();
    mPendingTextChange.Clear();
    mNeedsToNotifyIMEOfTextChange = false;
  }
  void PostSelectionChangeNotification();
  void MaybeNotifyIMEOfSelectionChange(bool aCausedByComposition,
                                       bool aCausedBySelectionEvent,
                                       bool aOccurredDuringComposition);
  void ClearNotifyingIMEOfSelectionChange() {
    mNeedsToNotifyIMEOfSelectionChange = false;
  }
  enum class Immediately : bool { No, Yes };
  void PostLayoutChangeNotification(Immediately aImmediately);
  void MaybeNotifyIMEOfLayoutChange(Immediately aImmediately);
  void CancelNotifyingIMEOfLayoutChange();
  void ClearNotifyingIMEOfLayoutChange() {
    mTicksUntilNotifyIMEOfLayoutChange = 0;
  }
  void PostCompositionEventHandledNotification();
  void ClearNotifyingIMEOfCompositionEventHandled() {
    mNeedsToNotifyIMEOfCompositionEventHandled = false;
  }

  [[nodiscard]] bool HasPendingContentChangeNotification() const {
    return mIMEHasFocus && (mNeedsToNotifyIMEOfTextChange ||
                            mNeedsToNotifyIMEOfSelectionChange ||
                            mTicksUntilNotifyIMEOfLayoutChange);
  }
  void ClearNotifyingIMEOfContentChange() {
    ClearNotifyingIMEOfTextChange();
    ClearNotifyingIMEOfSelectionChange();
    ClearNotifyingIMEOfLayoutChange();
  }

  void ContentAdded(nsINode* aContainer, nsIContent* aFirstContent,
                    nsIContent* aLastContent);

  enum class DOMChanged : bool { No, Yes };

  














  void AddPendingTextChange(const RawRangeBoundary& aStart,
                            const RawRangeBoundary& aEnd, int64_t aDifference,
                            DOMChanged aDOMChanged);

  





  void FlushPendingTextChange();

  


  void MergeTextChangeData(const TextChangeData& aTextChangeData);

  void ObserveEditableNode();
  


  void NotifyIMEOfBlur();
  


  void UnregisterObservers();
  void FlushMergeableNotifications();
  [[nodiscard]] bool NeedsTextChangeNotification() const {
    return mIMENotificationRequests && mIMENotificationRequests->contains(
                                           IMENotificationRequest::TextChange);
  }
  [[nodiscard]] bool NeedsLayoutChangeNotification() const {
    return mIMENotificationRequests &&
           mIMENotificationRequests->contains(
               IMENotificationRequest::LayoutChange);
  }
  void ClearPendingNotifications() {
    ClearNotifyingIMEOfFocusSet();
    ClearNotifyingIMEOfContentChange();
    ClearNotifyingIMEOfCompositionEventHandled();
  }
  [[nodiscard]] bool HasPendingNotifications() const {
    return mNeedsToNotifyIMEOfFocusSet ||
           HasPendingContentChangeNotification() ||
           (mIMEHasFocus && mNeedsToNotifyIMEOfCompositionEventHandled);
  }

  


  MOZ_CAN_RUN_SCRIPT_BOUNDARY bool UpdateSelectionCache();

  



  [[nodiscard]] static nsINode* GetMostDistantInclusiveEditableAncestorNode(
      const nsPresContext& aPresContext, const dom::Element* aElement);

  nsCOMPtr<nsIWidget> mWidget;
  
  
  
  nsCOMPtr<nsIWidget> mFocusedWidget;
  
  
  RefPtr<dom::Element> mRootElement;
  
  
  
  nsCOMPtr<nsINode> mRootEditableNodeOrTextControlElement;
  nsCOMPtr<nsIDocShell> mDocShell;
  RefPtr<EditorBase> mEditorBase;

  



  class AChangeEvent : public Runnable {
   protected:
    enum ChangeEventType {
      eChangeEventType_Focus,
      eChangeEventType_Content,
      eChangeEventType_ContentLayoutChangeOnly,
      eChangeEventType_CompositionEventHandled
    };
    friend auto format_as(ChangeEventType aType) {
      switch (aType) {
        case eChangeEventType_Focus:
          return "eChangeEventType_Focus";
        case eChangeEventType_Content:
          return "eChangeEventType_Content";
        case eChangeEventType_ContentLayoutChangeOnly:
          return "eChangeEventType_ContentLayoutChangeOnly";
        case eChangeEventType_CompositionEventHandled:
          return "eChangeEventType_CompositionEventHandled";
      }
      return "<illegal value>";
    }

    explicit AChangeEvent(const char* aName,
                          IMEContentObserver* aIMEContentObserver)
        : Runnable(aName),
          mIMEContentObserver(do_GetWeakReference(
              static_cast<nsIReflowObserver*>(aIMEContentObserver))) {
      MOZ_ASSERT(aIMEContentObserver);
    }

    already_AddRefed<IMEContentObserver> GetObserver() const {
      nsCOMPtr<nsIReflowObserver> observer =
          do_QueryReferent(mIMEContentObserver);
      return observer.forget().downcast<IMEContentObserver>();
    }

    nsWeakPtr mIMEContentObserver;

    


    [[nodiscard]] bool CanNotifyIME(IMEContentObserver&,
                                    ChangeEventType aChangeEventType) const;

    


    [[nodiscard]] bool IsSafeToNotifyIME(IMEContentObserver&,
                                         ChangeEventType) const;

    enum class PreSendingNotificationState {
      
      Abort,
      
      SendLater,
      
      Send,
    };

    


    [[nodiscard]] PreSendingNotificationState
    FlushPendingNotificationsOfDocument(IMEContentObserver&, ChangeEventType);
  };

  class IMENotificationSender : public AChangeEvent {
   public:
    explicit IMENotificationSender(IMEContentObserver* aIMEContentObserver)
        : AChangeEvent("IMENotificationSender", aIMEContentObserver) {}
    MOZ_CAN_RUN_SCRIPT_BOUNDARY NS_IMETHOD Run() override {
      return RunInternal(true);
    }

    void Dispatch(IMEContentObserver&);

    MOZ_CAN_RUN_SCRIPT void RunSync() { RunInternal(false); }

   private:
    MOZ_CAN_RUN_SCRIPT nsresult RunInternal(bool aCalledAsync);
    MOZ_CAN_RUN_SCRIPT void SendFocusSet(IMEContentObserver&);
    MOZ_CAN_RUN_SCRIPT void MaybeSendContentChange(IMEContentObserver&);
    void SendCompositionEventHandled(IMEContentObserver&);

    [[nodiscard]] static bool AllowToNotifyIMEOfLayoutChange(
        const IMEContentObserver&);

    enum class ContentChangeEventType {
      Text,
      Selection,
      Layout,
    };
    using ContentChangeEventTypes = EnumSet<ContentChangeEventType>;
    [[nodiscard]] static ContentChangeEventTypes ComputeContentChangeEventTypes(
        const IMEContentObserver&);

    bool mIsEnqueued = false;
    bool mIsRunning = false;
  };

  
  RefPtr<IMENotificationSender> mQueuedSender;

  








  class DocumentObserver final : public nsStubDocumentObserver {
   public:
    DocumentObserver() = delete;
    explicit DocumentObserver(IMEContentObserver& aIMEContentObserver)
        : mIMEContentObserver(&aIMEContentObserver), mDocumentUpdating(0) {
      SetEnabledCallbacks(nsIMutationObserver::kBeginUpdate |
                          nsIMutationObserver::kEndUpdate);
    }

    NS_DECL_CYCLE_COLLECTION_CLASS(DocumentObserver)
    NS_DECL_CYCLE_COLLECTING_ISUPPORTS_FINAL
    NS_DECL_NSIDOCUMENTOBSERVER_BEGINUPDATE
    NS_DECL_NSIDOCUMENTOBSERVER_ENDUPDATE

    void Observe(dom::Document*);
    void StopObserving();
    void Destroy();

    bool Destroyed() const { return !mIMEContentObserver; }
    bool IsObserving() const { return mDocument != nullptr; }
    bool IsUpdating() const { return mDocumentUpdating != 0; }

   private:
    virtual ~DocumentObserver() { Destroy(); }

    RefPtr<IMEContentObserver> mIMEContentObserver;
    RefPtr<dom::Document> mDocument;
    uint32_t mDocumentUpdating;
  };
  RefPtr<DocumentObserver> mDocumentObserver;

  










  struct PendingTextChange {
    




    struct Point {
      [[nodiscard]] bool IsSet() const { return !!mContainer; }
      [[nodiscard]] RawRangeBoundary AsRaw() const;
      void Set(const RawRangeBoundary& aPoint);
      



      [[nodiscard]] Maybe<int32_t> Compare(
          const RawRangeBoundary& aPoint,
          const dom::Element& aRootElement) const;
      [[nodiscard]] bool IsValidIn(const dom::Element& aRootElement) const;

      




      void ContentWillBeRemoved(const nsIContent& aContent,
                                const dom::Element& aRootElement);

      




      void CharacterDataChanged(const dom::Text& aText,
                                const CharacterDataChangeInfo& aInfo,
                                uint32_t aOffsetIfReplaced);

      



      [[nodiscard]] nsIContent* GetOutermostNonContainerElement(
          const dom::Element& aRootElement) const;

      bool operator==(const Point& aOther) const {
        return mContainer == aOther.mContainer && mRef == aOther.mRef &&
               mOffset == aOther.mOffset;
      }
      bool operator!=(const Point& aOther) const { return !(*this == aOther); }
      void Clear() {
        mContainer = nullptr;
        mRef = nullptr;
        mOffset = 0;
      }

      nsCOMPtr<nsINode> mContainer;
      nsCOMPtr<nsIContent> mRef;
      uint32_t mOffset = 0;
    };

    [[nodiscard]] bool HasChange() const { return mStart.IsSet(); }
    void Clear() {
      mStart.Clear();
      mEnd.Clear();
      mDifference = 0;
      mCausedOnlyByComposition = true;
      mIncludingChangesDuringComposition = false;
      mIncludingChangesWithoutComposition = false;
#ifdef DEBUG
      mFlatTextLengthBeforeChange.reset();
#endif
    }

    


    void SetToAllContentOf(dom::Element& aRootElement);

    



    void ContentWillBeRemoved(const nsIContent& aContent,
                              const dom::Element& aRootElement);

    




    void CharacterDataChanged(const dom::Text& aText,
                              const CharacterDataChangeInfo& aInfo);

    






    void MoveOutOfNonContainerElements(const dom::Element& aRootElement);

    



    [[nodiscard]] Result<std::pair<uint32_t, uint32_t>, nsresult>
    ComputeStartOffsetAndLength(const dom::Element& aRootElement) const;

    



    void MergeCompositionState(bool aCausedByComposition,
                               bool aOccurredDuringComposition);

    Point mStart;
    Point mEnd;
    
    int64_t mDifference = 0;
    
    
    bool mCausedOnlyByComposition = true;
    bool mIncludingChangesDuringComposition = false;
    bool mIncludingChangesWithoutComposition = false;
#ifdef DEBUG
    
    
    
    Maybe<uint32_t> mFlatTextLengthBeforeChange;
#endif
  };
  PendingTextChange mPendingTextChange;

  TextChangeData mTextChangeData;

  
  
  
  SelectionChangeData mSelectionData;

  EventStateManager* mESM = nullptr;

  const IMENotificationRequests* mIMENotificationRequests = nullptr;
  int64_t mPreCharacterDataChangeLength = -1;
  uint32_t mSuppressNotifications = 0;

  
  
  uint32_t mTextControlValueLength = 0;

  
  
  
  IMEMessage mSendingNotification = widget::NOTIFY_IME_OF_NOTHING;

  
  
  uint8_t mTicksUntilNotifyIMEOfLayoutChange = 0;

  bool mIsObserving = false;
  bool mIsTextControl = false;
  bool mIsForEditContext = false;
  bool mIMEHasFocus = false;
  bool mNeedsToNotifyIMEOfFocusSet = false;
  bool mNeedsToNotifyIMEOfTextChange = false;
  bool mNeedsToNotifyIMEOfSelectionChange = false;
  bool mNeedsToNotifyIMEOfCompositionEventHandled = false;
  
  
  bool mIsHandlingQueryContentEvent = false;
};

}  

#endif  
