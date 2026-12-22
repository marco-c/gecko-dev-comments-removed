



#include "ContentCache.h"

#include <utility>

#include "IMEData.h"
#include "TextEvents.h"
#include "mozilla/Assertions.h"
#include "mozilla/IMEStateManager.h"
#include "mozilla/IntegerPrintfMacros.h"
#include "mozilla/Logging.h"
#include "mozilla/MiscEvents.h"
#include "mozilla/RefPtr.h"
#include "mozilla/TextComposition.h"
#include "mozilla/dom/BrowserParent.h"
#include "nsExceptionHandler.h"
#include "nsIWidget.h"
#include "nsPrintfCString.h"

namespace mozilla {

using namespace dom;
using namespace widget;

static const char* GetNotificationName(const IMENotification* aNotification) {
  if (!aNotification) {
    return "Not notification";
  }
  return ToChar(aNotification->mMessage);
}





LazyLogModule sContentCacheLog("ContentCacheWidgets");

bool ContentCache::IsValid() const {
  if (mText.isNothing()) {
    
    if (NS_WARN_IF(mSelection.isSome()) || NS_WARN_IF(mCaret.isSome())) {
      return false;
    }
  } else {
    
    if (mSelection.isSome() && NS_WARN_IF(!mSelection->IsValidIn(*mText))) {
      return false;
    }

    
    if (mCaret.isSome() &&
        (NS_WARN_IF(mSelection.isNothing()) ||
         NS_WARN_IF(!mSelection->mHasRange) ||
         NS_WARN_IF(mSelection->StartOffset() != mCaret->Offset()))) {
      return false;
    }
  }

  
  
  
  if (mTextRectArray.isSome()) {
    if (NS_WARN_IF(mCompositionStart.isNothing())) {
      return false;
    }
  }

  return true;
}

void ContentCache::AssertIfInvalid() const {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
  if (IsValid()) {
    return;
  }

  
  
  
  nsPrintfCString info(
      "ContentCache={ mText=%s, mSelection=%s, mCaret=%s, mTextRectArray=%s, "
      "mCompositionStart=%s }\n",
      
      mText.isNothing()
          ? "Nothing"
          : nsPrintfCString("{ Length()=%zu }", mText->Length()).get(),
      mSelection.isNothing()
          ? "Nothing"
          : nsPrintfCString("{ mAnchor=%u, mFocus=%u }", mSelection->mAnchor,
                            mSelection->mFocus)
                .get(),
      mCaret.isNothing()
          ? "Nothing"
          : nsPrintfCString("{ mOffset=%u }", mCaret->mOffset).get(),
      mTextRectArray.isNothing()
          ? "Nothing"
          : nsPrintfCString("{ Length()=%u }", mTextRectArray->Length()).get(),
      mCompositionStart.isNothing()
          ? "Nothing"
          : nsPrintfCString("%u", mCompositionStart.value()).get());
  CrashReporter::AppendAppNotesToCrashReport(info);
  NS_WARNING(info.get());
  MOZ_DIAGNOSTIC_CRASH("Invalid ContentCache data");
#endif  
}





void ContentCacheInChild::Clear() {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info, "{} Clear()",
              static_cast<void*>(this));

  mCompositionStart.reset();
  mLastCommit.reset();
  mText.reset();
  mSelection.reset();
  mFirstCharRect.SetEmpty();
  mCaret.reset();
  mTextRectArray.reset();
  mLastCommitStringTextRectArray.reset();
  mEditorRect.SetEmpty();
}

void ContentCacheInChild::OnCompositionEvent(
    const WidgetCompositionEvent& aCompositionEvent) {
  if (aCompositionEvent.CausesDOMCompositionEndEvent()) {
    RefPtr<TextComposition> composition =
        IMEStateManager::GetTextCompositionFor(aCompositionEvent.mWidget);
    if (composition) {
      nsAutoString lastCommitString;
      if (aCompositionEvent.mMessage == eCompositionCommitAsIs) {
        lastCommitString = composition->CommitStringIfCommittedAsIs();
      } else {
        lastCommitString = aCompositionEvent.mData;
      }
      
      
      if (!lastCommitString.IsEmpty()) {
        mLastCommit = Some(OffsetAndData<uint32_t>(
            composition->NativeOffsetOfStartComposition(), lastCommitString));
        MOZ_LOG_FMT(
            sContentCacheLog, LogLevel::Debug,
            "{} OnCompositionEvent(), stored last composition string data "
            "(aCompositionEvent={{ mMessage={}, mData=\"{}\" }}, "
            "mLastCommit={})",
            static_cast<void*>(this), ToChar(aCompositionEvent.mMessage),
            PrintStringDetail(
                aCompositionEvent.mData,
                PrintStringDetail::kMaxLengthForCompositionString),
            mLastCommit);
        return;
      }
    }
  }
  if (mLastCommit.isSome()) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Debug,
        "{} OnCompositionEvent(), resetting the last composition string data "
        "(aCompositionEvent={{ mMessage={}, mData=\"{}\" }}, "
        "mLastCommit={})",
        static_cast<void*>(this), ToChar(aCompositionEvent.mMessage),
        PrintStringDetail(aCompositionEvent.mData,
                          PrintStringDetail::kMaxLengthForCompositionString),
        mLastCommit);
    mLastCommit.reset();
  }
}

bool ContentCacheInChild::CacheAll(nsIWidget* aWidget,
                                   const IMENotification* aNotification) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheAll(aWidget={}, aNotification={})",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification));

  const bool textCached = CacheText(aWidget, aNotification);
  const bool editorRectCached = CacheEditorRect(aWidget, aNotification);
  AssertIfInvalid();
  return (textCached || editorRectCached) && IsValid();
}

bool ContentCacheInChild::CacheSelection(nsIWidget* aWidget,
                                         const IMENotification* aNotification) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheSelection(aWidget={}, aNotification={}), mText={}",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification),
              PrintStringDetail(mText, PrintStringDetail::kMaxLengthForEditor));

  mSelection.reset();
  mCaret.reset();

  if (mText.isNothing()) {
    return false;
  }

  WidgetQueryContentEvent querySelectedTextEvent(true, eQuerySelectedText,
                                                 aWidget);
  
  
  
  querySelectedTextEvent.mInput.mNeedsToFlushLayout = false;
  aWidget->DispatchEvent(&querySelectedTextEvent);
  if (NS_WARN_IF(querySelectedTextEvent.Failed())) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Error,
        "{} CacheSelection(), FAILED, couldn't retrieve the selected text",
        static_cast<void*>(this));
    
    
  }
  
  
  
  
  
  
  else if (NS_WARN_IF(!querySelectedTextEvent.mReply->mIsEditableContent)) {
    MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                "{} CacheSelection(), FAILED, editable content had already "
                "been blurred",
                static_cast<void*>(this));
    AssertIfInvalid();
    return false;
  } else {
    mSelection.emplace(querySelectedTextEvent);
  }

  return (CacheCaretAndTextRects(aWidget, aNotification) ||
          querySelectedTextEvent.Succeeded()) &&
         IsValid();
}

bool ContentCacheInChild::CacheCaret(nsIWidget* aWidget,
                                     const IMENotification* aNotification) {
  mCaret.reset();

  if (mSelection.isNothing()) {
    return false;
  }

  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheCaret(aWidget={}, aNotification={})",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification));

  if (mSelection->mHasRange) {
    
    const uint32_t offset = mSelection->StartOffset();

    WidgetQueryContentEvent queryCaretRectEvent(true, eQueryCaretRect, aWidget);
    queryCaretRectEvent.InitForQueryCaretRect(offset);
    
    
    
    queryCaretRectEvent.mInput.mNeedsToFlushLayout = false;
    aWidget->DispatchEvent(&queryCaretRectEvent);
    if (NS_WARN_IF(queryCaretRectEvent.Failed())) {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                  "{}   CacheCaret(), FAILED, couldn't retrieve the caret rect "
                  "at offset={}",
                  static_cast<void*>(this), offset);
      return false;
    }
    mCaret.emplace(offset, queryCaretRectEvent.mReply->mRect);
  }
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{}   CacheCaret(), Succeeded, mSelection={}, mCaret={}",
              static_cast<void*>(this), mSelection, mCaret);
  AssertIfInvalid();
  return IsValid();
}

bool ContentCacheInChild::CacheEditorRect(
    nsIWidget* aWidget, const IMENotification* aNotification) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheEditorRect(aWidget={}, aNotification={})",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification));

  WidgetQueryContentEvent queryEditorRectEvent(true, eQueryEditorRect, aWidget);
  
  
  
  queryEditorRectEvent.mInput.mNeedsToFlushLayout = false;
  aWidget->DispatchEvent(&queryEditorRectEvent);
  if (NS_WARN_IF(queryEditorRectEvent.Failed())) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Error,
        "{}   CacheEditorRect(), FAILED, couldn't retrieve the editor rect",
        static_cast<void*>(this));
    return false;
  }
  
  
  
  if (NS_WARN_IF(!queryEditorRectEvent.mReply->mIsEditableContent)) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Error,
        "{}   CacheText(), FAILED, editable content had already been blurred",
        static_cast<void*>(this));
    return false;
  }
  mEditorRect = queryEditorRectEvent.mReply->mRect;
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{}   CacheEditorRect(), Succeeded, mEditorRect={}",
              static_cast<void*>(this), mEditorRect);
  return true;
}

bool ContentCacheInChild::CacheCaretAndTextRects(
    nsIWidget* aWidget, const IMENotification* aNotification) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheCaretAndTextRects(aWidget={}, aNotification={})",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification));

  const bool caretCached = CacheCaret(aWidget, aNotification);
  const bool textRectsCached = CacheTextRects(aWidget, aNotification);
  AssertIfInvalid();
  return (caretCached || textRectsCached) && IsValid();
}

bool ContentCacheInChild::CacheText(nsIWidget* aWidget,
                                    const IMENotification* aNotification) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheText(aWidget={}, aNotification={})",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification));

  WidgetQueryContentEvent queryTextContentEvent(true, eQueryTextContent,
                                                aWidget);
  queryTextContentEvent.InitForQueryTextContent(0, UINT32_MAX);
  
  
  
  queryTextContentEvent.mInput.mNeedsToFlushLayout = false;
  aWidget->DispatchEvent(&queryTextContentEvent);
  if (NS_WARN_IF(queryTextContentEvent.Failed())) {
    MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                "{}   CacheText(), FAILED, couldn't retrieve whole text",
                static_cast<void*>(this));
    mText.reset();
  }
  
  
  
  else if (NS_WARN_IF(!queryTextContentEvent.mReply->mIsEditableContent)) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Error,
        "{}   CacheText(), FAILED, editable content had already been blurred",
        static_cast<void*>(this));
    mText.reset();
  } else {
    mText = Some(nsString(queryTextContentEvent.mReply->DataRef()));
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Info,
        "{}   CacheText(), Succeeded, mText={}", static_cast<void*>(this),
        PrintStringDetail(mText, PrintStringDetail::kMaxLengthForEditor));
  }

  
  
  if (mLastCommit.isSome() &&
      (mText.isNothing() ||
       nsDependentSubstring(mText.ref(), mLastCommit->StartOffset(),
                            mLastCommit->Length()) != mLastCommit->DataRef())) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Debug,
        "{}   CacheText(), resetting the last composition string data "
        "(mLastCommit={}, current string=\"{}\")",
        static_cast<void*>(this), mLastCommit,
        mText.isSome()
            ? PrintStringDetail(
                  nsDependentSubstring(mText.ref(), mLastCommit->StartOffset(),
                                       mLastCommit->Length()),
                  PrintStringDetail::kMaxLengthForCompositionString)
            : EmptyCString());
    mLastCommit.reset();
  }

  
  
  
  if (MOZ_UNLIKELY(mText.isNothing())) {
    mSelection.reset();
    mCaret.reset();
    mTextRectArray.reset();
    AssertIfInvalid();
    return false;
  }

  return CacheSelection(aWidget, aNotification);
}

bool ContentCacheInChild::QueryCharRect(nsIWidget* aWidget, uint32_t aOffset,
                                        LayoutDeviceIntRect& aCharRect) const {
  aCharRect.SetEmpty();

  WidgetQueryContentEvent queryTextRectEvent(true, eQueryTextRect, aWidget);
  queryTextRectEvent.InitForQueryTextRect(aOffset, 1);
  
  
  
  queryTextRectEvent.mInput.mNeedsToFlushLayout = false;
  aWidget->DispatchEvent(&queryTextRectEvent);
  if (NS_WARN_IF(queryTextRectEvent.Failed())) {
    return false;
  }
  aCharRect = queryTextRectEvent.mReply->mRect;

  
  if (NS_WARN_IF(!aCharRect.Height())) {
    aCharRect.SetHeight(1);
  }
  if (NS_WARN_IF(!aCharRect.Width())) {
    aCharRect.SetWidth(1);
  }
  return true;
}

bool ContentCacheInChild::QueryCharRectArray(nsIWidget* aWidget,
                                             uint32_t aOffset, uint32_t aLength,
                                             RectArray& aCharRectArray) const {
  WidgetQueryContentEvent queryTextRectsEvent(true, eQueryTextRectArray,
                                              aWidget);
  queryTextRectsEvent.InitForQueryTextRectArray(aOffset, aLength);
  
  
  
  queryTextRectsEvent.mInput.mNeedsToFlushLayout = false;
  aWidget->DispatchEvent(&queryTextRectsEvent);
  if (NS_WARN_IF(queryTextRectsEvent.Failed())) {
    aCharRectArray.Clear();
    return false;
  }
  aCharRectArray = std::move(queryTextRectsEvent.mReply->mRectArray);
  return true;
}

bool ContentCacheInChild::CacheTextRects(nsIWidget* aWidget,
                                         const IMENotification* aNotification) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} CacheTextRects(aWidget={}, aNotification={}), mCaret={}",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              GetNotificationName(aNotification), mCaret);

  if (mSelection.isSome()) {
    mSelection->ClearRects();
  }

  
  RefPtr<TextComposition> textComposition =
      IMEStateManager::GetTextCompositionFor(aWidget);
  if (textComposition) {
    
    
    mCompositionStart = Some(textComposition->NativeOffsetOfStartComposition());
    
    
    
    
    
    
    uint32_t length = textComposition->LastData().Length() + 1;
    mTextRectArray.reset();
    RectArray rects;
    if (NS_WARN_IF(!QueryCharRectArray(aWidget, mCompositionStart.value(),
                                       length, rects))) {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                  "{}   CacheTextRects(), FAILED, couldn't retrieve text rect "
                  "array of the composition string",
                  static_cast<void*>(this));
    } else {
      mTextRectArray = Some(TextRectArray(mCompositionStart.value()));
      mTextRectArray->mRects = std::move(rects);
    }
  } else {
    mCompositionStart.reset();
    mTextRectArray.reset();
  }

  if (mSelection.isSome()) {
    
    
    if (mSelection->mHasRange && mTextRectArray.isSome() &&
        mTextRectArray->IsOffsetInRange(mSelection->mAnchor) &&
        (!mSelection->mAnchor ||
         mTextRectArray->IsOffsetInRange(mSelection->mAnchor - 1))) {
      mSelection->mAnchorCharRects[eNextCharRect] =
          mTextRectArray->GetRect(mSelection->mAnchor);
      if (mSelection->mAnchor) {
        mSelection->mAnchorCharRects[ePrevCharRect] =
            mTextRectArray->GetRect(mSelection->mAnchor - 1);
      }
    }
    
    else {
      RectArray rects;
      const uint32_t startOffset = mSelection->mHasRange && mSelection->mAnchor
                                       ? mSelection->mAnchor - 1u
                                       : 0u;
      const uint32_t length =
          mSelection->mHasRange && mSelection->mAnchor ? 2u : 1u;
      if (NS_WARN_IF(
              !QueryCharRectArray(aWidget, startOffset, length, rects))) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   CacheTextRects(), FAILED, couldn't retrieve text "
                    "rect array around the selection mSelection={}",
                    static_cast<void*>(this), mSelection);
        MOZ_ASSERT_IF(mSelection.isSome(),
                      mSelection->mAnchorCharRects[ePrevCharRect].IsEmpty());
        MOZ_ASSERT_IF(mSelection.isSome(),
                      mSelection->mAnchorCharRects[eNextCharRect].IsEmpty());
      } else if (rects.Length()) {
        if (rects.Length() > 1) {
          mSelection->mAnchorCharRects[ePrevCharRect] = rects[0];
          mSelection->mAnchorCharRects[eNextCharRect] = rects[1];
        } else {
          mSelection->mAnchorCharRects[eNextCharRect] = rects[0];
          MOZ_ASSERT(mSelection->mAnchorCharRects[ePrevCharRect].IsEmpty());
        }
      }
    }

    
    
    
    if (mSelection->IsCollapsed()) {
      mSelection->mFocusCharRects[0] = mSelection->mAnchorCharRects[0];
      mSelection->mFocusCharRects[1] = mSelection->mAnchorCharRects[1];
    }
    
    else if (mTextRectArray.isSome() &&
             mTextRectArray->IsOffsetInRange(mSelection->mFocus) &&
             (!mSelection->mFocus ||
              mTextRectArray->IsOffsetInRange(mSelection->mFocus - 1))) {
      MOZ_ASSERT(mSelection->mHasRange);
      mSelection->mFocusCharRects[eNextCharRect] =
          mTextRectArray->GetRect(mSelection->mFocus);
      if (mSelection->mFocus) {
        mSelection->mFocusCharRects[ePrevCharRect] =
            mTextRectArray->GetRect(mSelection->mFocus - 1);
      }
    }
    
    else {
      MOZ_ASSERT(mSelection->mHasRange);
      RectArray rects;
      const uint32_t startOffset =
          mSelection->mFocus ? mSelection->mFocus - 1u : 0u;
      const uint32_t length = mSelection->mFocus ? 2u : 1u;
      if (NS_WARN_IF(
              !QueryCharRectArray(aWidget, startOffset, length, rects))) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   CacheTextRects(), FAILED, couldn't retrieve text "
                    "rect array around the selection focus mSelection={}",
                    static_cast<void*>(this), mSelection);
        MOZ_ASSERT_IF(mSelection.isSome(),
                      mSelection->mFocusCharRects[ePrevCharRect].IsEmpty());
        MOZ_ASSERT_IF(mSelection.isSome(),
                      mSelection->mFocusCharRects[eNextCharRect].IsEmpty());
      } else if (NS_WARN_IF(mSelection.isNothing())) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   CacheTextRects(), FAILED, mSelection was reset "
                    "during the call of QueryCharRectArray",
                    static_cast<void*>(this));
      } else {
        if (rects.Length() > 1) {
          mSelection->mFocusCharRects[ePrevCharRect] = rects[0];
          mSelection->mFocusCharRects[eNextCharRect] = rects[1];
        } else if (rects.Length()) {
          mSelection->mFocusCharRects[eNextCharRect] = rects[0];
          MOZ_ASSERT(mSelection->mFocusCharRects[ePrevCharRect].IsEmpty());
        }
      }
    }
  }

  
  
  
  
  if (mSelection.isSome() && mSelection->mHasRange &&
      !mSelection->IsCollapsed()) {
    WidgetQueryContentEvent queryTextRectEvent(true, eQueryTextRect, aWidget);
    queryTextRectEvent.InitForQueryTextRect(mSelection->StartOffset(),
                                            mSelection->Length());
    
    
    
    queryTextRectEvent.mInput.mNeedsToFlushLayout = false;
    aWidget->DispatchEvent(&queryTextRectEvent);
    if (NS_WARN_IF(queryTextRectEvent.Failed())) {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                  "{}   CacheTextRects(), FAILED, couldn't retrieve text rect "
                  "of whole selected text",
                  static_cast<void*>(this));
    } else {
      mSelection->mRect = queryTextRectEvent.mReply->mRect;
    }
  }

  
  
  if (mSelection.isSome() && mSelection->mHasRange && !mSelection->mFocus) {
    mFirstCharRect = mSelection->mFocusCharRects[eNextCharRect];
  } else if (mSelection.isSome() && mSelection->mHasRange &&
             mSelection->mFocus == 1) {
    mFirstCharRect = mSelection->mFocusCharRects[ePrevCharRect];
  } else if (mSelection.isSome() && mSelection->mHasRange &&
             !mSelection->mAnchor) {
    mFirstCharRect = mSelection->mAnchorCharRects[eNextCharRect];
  } else if (mSelection.isSome() && mSelection->mHasRange &&
             mSelection->mAnchor == 1) {
    mFirstCharRect = mSelection->mFocusCharRects[ePrevCharRect];
  } else if (mTextRectArray.isSome() && mTextRectArray->IsOffsetInRange(0u)) {
    mFirstCharRect = mTextRectArray->GetRect(0u);
  } else {
    LayoutDeviceIntRect charRect;
    if (MOZ_UNLIKELY(NS_WARN_IF(!QueryCharRect(aWidget, 0, charRect)))) {
      MOZ_LOG_FMT(
          sContentCacheLog, LogLevel::Error,
          "{}   CacheTextRects(), FAILED, couldn't retrieve first char rect",
          static_cast<void*>(this));
      mFirstCharRect.SetEmpty();
    } else {
      mFirstCharRect = charRect;
    }
  }

  
  
  
  
  if (mLastCommit.isSome()) {
    RectArray rects;
    mLastCommitStringTextRectArray =
        Some(TextRectArray(mLastCommit->StartOffset()));
    if (mLastCommit->Length() == 1 && mSelection.isSome() &&
        mSelection->mHasRange &&
        mSelection->mAnchor - 1 == mLastCommit->StartOffset() &&
        !mSelection->mAnchorCharRects[ePrevCharRect].IsEmpty()) {
      mLastCommitStringTextRectArray->mRects.AppendElement(
          mSelection->mAnchorCharRects[ePrevCharRect]);
    } else if (NS_WARN_IF(!QueryCharRectArray(aWidget,
                                              mLastCommit->StartOffset(),
                                              mLastCommit->Length(), rects))) {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                  "{}   CacheTextRects(), FAILED, couldn't retrieve text rect "
                  "array of the last commit string",
                  static_cast<void*>(this));
      mLastCommitStringTextRectArray.reset();
      mLastCommit.reset();
    } else {
      mLastCommitStringTextRectArray->mRects = std::move(rects);
    }
    MOZ_ASSERT((mLastCommitStringTextRectArray.isSome()
                    ? mLastCommitStringTextRectArray->mRects.Length()
                    : 0) == (mLastCommit.isSome() ? mLastCommit->Length() : 0));
  } else {
    mLastCommitStringTextRectArray.reset();
  }

  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{}   CacheTextRects(), Succeeded, "
              "mText={}, mTextRectArray={}, mSelection={}, "
              "mFirstCharRect={}, mLastCommitStringTextRectArray={}",
              static_cast<void*>(this),
              PrintStringDetail(mText, PrintStringDetail::kMaxLengthForEditor),
              mTextRectArray, mSelection, mFirstCharRect,
              mLastCommitStringTextRectArray);
  AssertIfInvalid();
  return IsValid();
}

bool ContentCacheInChild::SetSelection(
    nsIWidget* aWidget,
    const IMENotification::SelectionChangeData& aSelectionChangeData) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} SetSelection(aSelectionChangeData={}), mText={}",
              static_cast<void*>(this), aSelectionChangeData,
              PrintStringDetail(mText, PrintStringDetail::kMaxLengthForEditor));

  if (MOZ_UNLIKELY(mText.isNothing())) {
    return false;
  }

  mSelection = Some(Selection(aSelectionChangeData));

  if (mLastCommit.isSome()) {
    
    
    if (!mSelection->mHasRange || !mSelection->IsCollapsed() ||
        mSelection->mAnchor != mLastCommit->EndOffset()) {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Debug,
                  "{}   SetSelection(), forgetting last commit composition "
                  "data (mSelection={}, mLastCommit={})",
                  static_cast<void*>(this), mSelection, mLastCommit);
      mLastCommit.reset();
    }
  }

  CacheCaret(aWidget);
  CacheTextRects(aWidget);

  return mSelection.isSome() && IsValid();
}





ContentCacheInParent::ContentCacheInParent(BrowserParent& aBrowserParent)
    : mBrowserParent(aBrowserParent),
      mCommitStringByRequest(nullptr),
      mPendingCommitLength(0),
      mIsChildIgnoringCompositionEvents(false) {}

void ContentCacheInParent::AssignContent(const ContentCache& aOther,
                                         nsIWidget* aWidget,
                                         const IMENotification* aNotification) {
  MOZ_DIAGNOSTIC_ASSERT(aOther.IsValid());

  mText = aOther.mText;
  mSelection = aOther.mSelection;
  mFirstCharRect = aOther.mFirstCharRect;
  mCaret = aOther.mCaret;
  mTextRectArray = aOther.mTextRectArray;
  mLastCommitStringTextRectArray = aOther.mLastCommitStringTextRectArray;
  mEditorRect = aOther.mEditorRect;

  
  
  
  
  if (WidgetHasComposition() && mHandlingCompositions.Length() == 1 &&
      mCompositionStart.isSome()) {
    IMEStateManager::MaybeStartOffsetUpdatedInChild(aWidget,
                                                    mCompositionStart.value());
  }

  
  
  
  
  mCompositionStartInChild = aOther.mCompositionStart;
  if (WidgetHasComposition() || HasPendingCommit()) {
    if (mCompositionStartInChild.isSome()) {
      if (mCompositionStart.valueOr(UINT32_MAX) !=
          mCompositionStartInChild.value()) {
        mCompositionStart = mCompositionStartInChild;
        mPendingCommitLength = 0;
      }
    } else if (mCompositionStart.isSome() && mSelection.isSome() &&
               mSelection->mHasRange &&
               mCompositionStart.value() != mSelection->StartOffset()) {
      mCompositionStart = Some(mSelection->StartOffset());
      mPendingCommitLength = 0;
    }
  }

  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{}   AssignContent(aNotification={}), "
              "Succeeded, mText={}, mSelection={}, mFirstCharRect={}, "
              "mCaret={}, mTextRectArray={}, WidgetHasComposition()={}, "
              "mHandlingCompositions.Length()={}, mCompositionStart={}, "
              "mPendingCommitLength={}, mEditorRect={}, "
              "mLastCommitStringTextRectArray={}",
              static_cast<void*>(this), GetNotificationName(aNotification),
              PrintStringDetail(mText, PrintStringDetail::kMaxLengthForEditor),
              mSelection, mFirstCharRect, mCaret, mTextRectArray,
              WidgetHasComposition(), mHandlingCompositions.Length(),
              mCompositionStart, mPendingCommitLength, mEditorRect,
              mLastCommitStringTextRectArray);
}

bool ContentCacheInParent::HandleQueryContentEvent(
    WidgetQueryContentEvent& aEvent, nsIWidget* aWidget) const {
  MOZ_ASSERT(aWidget);

  if (NS_WARN_IF(!aEvent.mInput.IsValidOffset())) {
    MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                "{} HandleQueryContentEvent(), FAILED due to invalid offset",
                static_cast<const void*>(this));
    return false;
  }

  if (NS_WARN_IF(!aEvent.mInput.IsValidEventMessage(aEvent.mMessage))) {
    MOZ_LOG_FMT(
        sContentCacheLog, LogLevel::Error,
        "{} HandleQueryContentEvent(), FAILED due to invalid event message",
        static_cast<const void*>(this));
    return false;
  }

  bool isRelativeToInsertionPoint = aEvent.mInput.mRelativeToInsertionPoint;
  if (isRelativeToInsertionPoint) {
    MOZ_LOG_FMT(sContentCacheLog, LogLevel::Debug,
                "{} HandleQueryContentEvent(), making offset absolute... "
                "aEvent={{ mMessage={}, mInput={{ mOffset={}, mLength={} }} "
                "}}, WidgetHasComposition()={}, HasPendingCommit()={}, "
                "mCompositionStart={}, mPendingCommitLength={}, mSelection={}",
                static_cast<const void*>(this), ToChar(aEvent.mMessage),
                aEvent.mInput.mOffset, aEvent.mInput.mLength,
                WidgetHasComposition(), HasPendingCommit(), mCompositionStart,
                mPendingCommitLength, mSelection);
    if (WidgetHasComposition() || HasPendingCommit()) {
      if (NS_WARN_IF(mCompositionStart.isNothing()) ||
          NS_WARN_IF(!aEvent.mInput.MakeOffsetAbsolute(
              mCompositionStart.value() + mPendingCommitLength))) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{} HandleQueryContentEvent(), FAILED due to "
                    "aEvent.mInput.MakeOffsetAbsolute(mCompositionStart + "
                    "mPendingCommitLength) failure, mCompositionStart={}, "
                    "mPendingCommitLength={}, aEvent={{ mMessage={}, mInput={{ "
                    "mOffset={}, mLength={} }} }}",
                    static_cast<const void*>(this), mCompositionStart,
                    mPendingCommitLength, ToChar(aEvent.mMessage),
                    aEvent.mInput.mOffset, aEvent.mInput.mLength);
        return false;
      }
    } else if (NS_WARN_IF(mSelection.isNothing())) {
      MOZ_LOG_FMT(
          sContentCacheLog, LogLevel::Error,
          "{} HandleQueryContentEvent(), FAILED due to mSelection is Nothing",
          static_cast<const void*>(this));
      return false;
    } else if (NS_WARN_IF(!mSelection->mHasRange)) {
      MOZ_LOG_FMT(
          sContentCacheLog, LogLevel::Error,
          "{} HandleQueryContentEvent(), FAILED due to there is no "
          "selection range, but the query requested with relative offset "
          "from selection",
          static_cast<const void*>(this));
      return false;
    } else if (NS_WARN_IF(!aEvent.mInput.MakeOffsetAbsolute(
                   mSelection->StartOffset() + mPendingCommitLength))) {
      MOZ_LOG_FMT(
          sContentCacheLog, LogLevel::Error,
          "{} HandleQueryContentEvent(), FAILED due to "
          "aEvent.mInput.MakeOffsetAbsolute(mSelection->StartOffset() + "
          "mPendingCommitLength) failure, mSelection={}, "
          "mPendingCommitLength={}, aEvent={{ mMessage={}, mInput={{ "
          "mOffset={}, mLength={} }} }}",
          static_cast<const void*>(this), mSelection, mPendingCommitLength,
          ToChar(aEvent.mMessage), aEvent.mInput.mOffset,
          aEvent.mInput.mLength);
      return false;
    }
  }

  switch (aEvent.mMessage) {
    case eQuerySelectedText:
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{} HandleQueryContentEvent(aEvent={{ "
                  "mMessage=eQuerySelectedText }}, aWidget={})",
                  static_cast<const void*>(this), static_cast<void*>(aWidget));
      if (NS_WARN_IF(mSelection.isNothing())) [[unlikely]] {
        
        
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   HandleQueryContentEvent(), FAILED because mSelection "
                    "is Nothing",
                    static_cast<const void*>(this));
        return false;
      }
      MOZ_DIAGNOSTIC_ASSERT(mText.isSome());
      MOZ_DIAGNOSTIC_ASSERT(mSelection->IsValidIn(*mText));
      aEvent.EmplaceReply();
      aEvent.mReply->mFocusedWidget = aWidget;
      if (mSelection->mHasRange) {
        if (MOZ_LIKELY(mText.isSome())) {
          aEvent.mReply->mOffsetAndData.emplace(
              mSelection->StartOffset(),
              Substring(mText.ref(), mSelection->StartOffset(),
                        mSelection->Length()),
              OffsetAndDataFor::SelectedString);
        } else {
          
          
          aEvent.mReply->mOffsetAndData.emplace(
              0u, EmptyString(), OffsetAndDataFor::SelectedString);
        }
      }
      aEvent.mReply->mWritingMode = mSelection->mWritingMode;
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{}   HandleQueryContentEvent(), Succeeded, aEvent={{ "
                  "mMessage=eQuerySelectedText, mReply={} }}",
                  static_cast<const void*>(this), aEvent.mReply);
      return true;
    case eQueryTextContent: {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{} HandleQueryContentEvent(aEvent={{ "
                  "mMessage=eQueryTextContent, mInput={{ mOffset={}, "
                  "mLength={} }} }}, aWidget={}), mText->Length()={}",
                  static_cast<const void*>(this), aEvent.mInput.mOffset,
                  aEvent.mInput.mLength, static_cast<void*>(aWidget),
                  mText.isSome() ? mText->Length() : 0u);
      if (MOZ_UNLIKELY(NS_WARN_IF(mText.isNothing()))) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   HandleQueryContentEvent(), FAILED because "
                    "there is no text data",
                    static_cast<const void*>(this));
        return false;
      }
      const uint32_t inputOffset = aEvent.mInput.mOffset;
      const uint32_t inputEndOffset = std::min<uint32_t>(
          aEvent.mInput.EndOffset(), mText.isSome() ? mText->Length() : 0u);
      if (MOZ_UNLIKELY(NS_WARN_IF(inputEndOffset < inputOffset))) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   HandleQueryContentEvent(), FAILED because "
                    "inputOffset={} is larger than inputEndOffset={}",
                    static_cast<const void*>(this), inputOffset,
                    inputEndOffset);
        return false;
      }
      aEvent.EmplaceReply();
      aEvent.mReply->mFocusedWidget = aWidget;
      const nsAString& textInQueriedRange =
          inputEndOffset > inputOffset
              ? static_cast<const nsAString&>(Substring(
                    mText.ref(), inputOffset, inputEndOffset - inputOffset))
              : static_cast<const nsAString&>(EmptyString());
      aEvent.mReply->mOffsetAndData.emplace(inputOffset, textInQueriedRange,
                                            OffsetAndDataFor::EditorString);
      
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{}   HandleQueryContentEvent(), Succeeded, aEvent={{ "
                  "mMessage=eQueryTextContent, mReply={} }}",
                  static_cast<const void*>(this), aEvent.mReply);
      return true;
    }
    case eQueryTextRect: {
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{} HandleQueryContentEvent("
                  "aEvent={{ mMessage=eQueryTextRect, mInput={{ mOffset={}, "
                  "mLength={} }} }}, aWidget={}), mText->Length()={}",
                  static_cast<const void*>(this), aEvent.mInput.mOffset,
                  aEvent.mInput.mLength, static_cast<void*>(aWidget),
                  mText.isSome() ? mText->Length() : 0u);
      
      
      
      
      LayoutDeviceIntRect textRect;
      if (aEvent.mInput.mLength) {
        if (MOZ_UNLIKELY(NS_WARN_IF(
                !GetUnionTextRects(aEvent.mInput.mOffset, aEvent.mInput.mLength,
                                   isRelativeToInsertionPoint, textRect)))) {
          
          MOZ_LOG_FMT(
              sContentCacheLog, LogLevel::Error,
              "{}   HandleQueryContentEvent(), FAILED to get union rect",
              static_cast<const void*>(this));
          return false;
        }
      } else {
        
        if (NS_WARN_IF(!GetCaretRect(aEvent.mInput.mOffset,
                                     isRelativeToInsertionPoint, textRect))) {
          MOZ_LOG_FMT(
              sContentCacheLog, LogLevel::Error,
              "{}   HandleQueryContentEvent(), FAILED to get caret rect",
              static_cast<const void*>(this));
          return false;
        }
      }
      aEvent.EmplaceReply();
      aEvent.mReply->mFocusedWidget = aWidget;
      aEvent.mReply->mRect = textRect;
      const nsAString& textInQueriedRange =
          mText.isSome() && aEvent.mInput.mOffset <
                                static_cast<int64_t>(
                                    mText.isSome() ? mText->Length() : 0u)
              ? static_cast<const nsAString&>(
                    Substring(mText.ref(), aEvent.mInput.mOffset,
                              mText->Length() >= aEvent.mInput.EndOffset()
                                  ? aEvent.mInput.mLength
                                  : UINT32_MAX))
              : static_cast<const nsAString&>(EmptyString());
      aEvent.mReply->mOffsetAndData.emplace(aEvent.mInput.mOffset,
                                            textInQueriedRange,
                                            OffsetAndDataFor::EditorString);
      
      aEvent.mReply->mWritingMode =
          mSelection.isSome() ? mSelection->mWritingMode : WritingMode();
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{}   HandleQueryContentEvent(), Succeeded, aEvent={{ "
                  "mMessage=eQueryTextRect mReply={} }}",
                  static_cast<const void*>(this), aEvent.mReply);
      return true;
    }
    case eQueryCaretRect: {
      MOZ_LOG_FMT(
          sContentCacheLog, LogLevel::Info,
          "{} HandleQueryContentEvent(aEvent={{ mMessage=eQueryCaretRect, "
          "mInput={{ mOffset={} }} }}, aWidget={}), mText->Length()={}",
          static_cast<const void*>(this), aEvent.mInput.mOffset,
          static_cast<void*>(aWidget), mText.isSome() ? mText->Length() : 0u);
      
      
      
      
      LayoutDeviceIntRect caretRect;
      if (NS_WARN_IF(!GetCaretRect(aEvent.mInput.mOffset,
                                   isRelativeToInsertionPoint, caretRect))) {
        MOZ_LOG_FMT(sContentCacheLog, LogLevel::Error,
                    "{}   HandleQueryContentEvent(),FAILED to get caret rect",
                    static_cast<const void*>(this));
        return false;
      }
      aEvent.EmplaceReply();
      aEvent.mReply->mFocusedWidget = aWidget;
      aEvent.mReply->mRect = caretRect;
      aEvent.mReply->mOffsetAndData.emplace(aEvent.mInput.mOffset,
                                            EmptyString(),
                                            OffsetAndDataFor::SelectedString);
      
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{}   HandleQueryContentEvent(), Succeeded, aEvent={{ "
                  "mMessage=eQueryCaretRect, mReply={} }}",
                  static_cast<const void*>(this), aEvent.mReply);
      return true;
    }
    case eQueryEditorRect:
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{} HandleQueryContentEvent(aEvent={{ "
                  "mMessage=eQueryEditorRect }}, aWidget={})",
                  static_cast<const void*>(this), static_cast<void*>(aWidget));
      
      
      aEvent.EmplaceReply();
      aEvent.mReply->mFocusedWidget = aWidget;
      aEvent.mReply->mRect = mEditorRect;
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{}   HandleQueryContentEvent(), Succeeded, aEvent={{ "
                  "mMessage=eQueryEditorRect, mReply={} }}",
                  static_cast<const void*>(this), aEvent.mReply);
      return true;
    default:
      aEvent.EmplaceReply();
      aEvent.mReply->mFocusedWidget = aWidget;
      if (NS_WARN_IF(aEvent.Failed())) {
        MOZ_LOG_FMT(
            sContentCacheLog, LogLevel::Error,
            "{} HandleQueryContentEvent(), FAILED due to not set enough "
            "data, aEvent={{ mMessage={}, mReply={} }}",
            static_cast<const void*>(this), ToChar(aEvent.mMessage),
            aEvent.mReply);
        return false;
      }
      MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
                  "{} HandleQueryContentEvent(), Succeeded, aEvent={{ "
                  "mMessage={}, mReply={} }}",
                  static_cast<const void*>(this), ToChar(aEvent.mMessage),
                  aEvent.mReply);
      return true;
  }
}

bool ContentCacheInParent::GetTextRect(uint32_t aOffset,
                                       bool aRoundToExistingOffset,
                                       LayoutDeviceIntRect& aTextRect) const {
  MOZ_LOG_FMT(
      sContentCacheLog, LogLevel::Info,
      "{} GetTextRect(aOffset={}, aRoundToExistingOffset={}), "
      "mTextRectArray={}, mSelection={}, mLastCommitStringTextRectArray={}",
      static_cast<const void*>(this), aOffset, aRoundToExistingOffset,
      mTextRectArray, mSelection, mLastCommitStringTextRectArray);

  if (!aOffset) {
    NS_WARNING_ASSERTION(!mFirstCharRect.IsEmpty(), "empty rect");
    aTextRect = mFirstCharRect;
    return !aTextRect.IsEmpty();
  }
  if (mSelection.isSome() && mSelection->mHasRange) {
    if (aOffset == mSelection->mAnchor) {
      NS_WARNING_ASSERTION(
          !mSelection->mAnchorCharRects[eNextCharRect].IsEmpty(), "empty rect");
      aTextRect = mSelection->mAnchorCharRects[eNextCharRect];
      return !aTextRect.IsEmpty();
    }
    if (mSelection->mAnchor && aOffset == mSelection->mAnchor - 1) {
      NS_WARNING_ASSERTION(
          !mSelection->mAnchorCharRects[ePrevCharRect].IsEmpty(), "empty rect");
      aTextRect = mSelection->mAnchorCharRects[ePrevCharRect];
      return !aTextRect.IsEmpty();
    }
    if (aOffset == mSelection->mFocus) {
      NS_WARNING_ASSERTION(
          !mSelection->mFocusCharRects[eNextCharRect].IsEmpty(), "empty rect");
      aTextRect = mSelection->mFocusCharRects[eNextCharRect];
      return !aTextRect.IsEmpty();
    }
    if (mSelection->mFocus && aOffset == mSelection->mFocus - 1) {
      NS_WARNING_ASSERTION(
          !mSelection->mFocusCharRects[ePrevCharRect].IsEmpty(), "empty rect");
      aTextRect = mSelection->mFocusCharRects[ePrevCharRect];
      return !aTextRect.IsEmpty();
    }
  }

  if (mTextRectArray.isSome() && mTextRectArray->IsOffsetInRange(aOffset)) {
    aTextRect = mTextRectArray->GetRect(aOffset);
    return !aTextRect.IsEmpty();
  }

  if (mLastCommitStringTextRectArray.isSome() &&
      mLastCommitStringTextRectArray->IsOffsetInRange(aOffset)) {
    aTextRect = mLastCommitStringTextRectArray->GetRect(aOffset);
    return !aTextRect.IsEmpty();
  }

  if (!aRoundToExistingOffset) {
    aTextRect.SetEmpty();
    return false;
  }

  if (mTextRectArray.isNothing() || !mTextRectArray->HasRects()) {
    
    
    
    if (mSelection.isNothing()) {
      
      aTextRect.SetEmpty();
      return false;
    }
    aTextRect = mSelection->StartCharRect();
    return !aTextRect.IsEmpty();
  }

  
  
  
  
  
  uint32_t offset = aOffset;
  if (offset < mTextRectArray->StartOffset()) {
    offset = mTextRectArray->StartOffset();
  } else {
    offset = mTextRectArray->EndOffset() - 1;
  }
  aTextRect = mTextRectArray->GetRect(offset);
  return !aTextRect.IsEmpty();
}

bool ContentCacheInParent::GetUnionTextRects(
    uint32_t aOffset, uint32_t aLength, bool aRoundToExistingOffset,
    LayoutDeviceIntRect& aUnionTextRect) const {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} GetUnionTextRects(aOffset={}, aLength={}, "
              "aRoundToExistingOffset={}), mTextRectArray={}, mSelection={}, "
              "mLastCommitStringTextRectArray={}",
              static_cast<const void*>(this), aOffset, aLength,
              aRoundToExistingOffset, mTextRectArray, mSelection,
              mLastCommitStringTextRectArray);

  CheckedInt<uint32_t> endOffset = CheckedInt<uint32_t>(aOffset) + aLength;
  if (!endOffset.isValid()) {
    return false;
  }

  if (mSelection.isSome() && !mSelection->IsCollapsed() &&
      aOffset == mSelection->StartOffset() && aLength == mSelection->Length()) {
    NS_WARNING_ASSERTION(!mSelection->mRect.IsEmpty(), "empty rect");
    aUnionTextRect = mSelection->mRect;
    return !aUnionTextRect.IsEmpty();
  }

  if (aLength == 1) {
    if (!aOffset) {
      NS_WARNING_ASSERTION(!mFirstCharRect.IsEmpty(), "empty rect");
      aUnionTextRect = mFirstCharRect;
      return !aUnionTextRect.IsEmpty();
    }
    if (mSelection.isSome() && mSelection->mHasRange) {
      if (aOffset == mSelection->mAnchor) {
        NS_WARNING_ASSERTION(
            !mSelection->mAnchorCharRects[eNextCharRect].IsEmpty(),
            "empty rect");
        aUnionTextRect = mSelection->mAnchorCharRects[eNextCharRect];
        return !aUnionTextRect.IsEmpty();
      }
      if (mSelection->mAnchor && aOffset == mSelection->mAnchor - 1) {
        NS_WARNING_ASSERTION(
            !mSelection->mAnchorCharRects[ePrevCharRect].IsEmpty(),
            "empty rect");
        aUnionTextRect = mSelection->mAnchorCharRects[ePrevCharRect];
        return !aUnionTextRect.IsEmpty();
      }
      if (aOffset == mSelection->mFocus) {
        NS_WARNING_ASSERTION(
            !mSelection->mFocusCharRects[eNextCharRect].IsEmpty(),
            "empty rect");
        aUnionTextRect = mSelection->mFocusCharRects[eNextCharRect];
        return !aUnionTextRect.IsEmpty();
      }
      if (mSelection->mFocus && aOffset == mSelection->mFocus - 1) {
        NS_WARNING_ASSERTION(
            !mSelection->mFocusCharRects[ePrevCharRect].IsEmpty(),
            "empty rect");
        aUnionTextRect = mSelection->mFocusCharRects[ePrevCharRect];
        return !aUnionTextRect.IsEmpty();
      }
    }
  }

  
  
  
  

  if (!aOffset && mSelection.isSome() && mSelection->mHasRange &&
      aOffset != mSelection->mAnchor && aOffset != mSelection->mFocus &&
      (mTextRectArray.isNothing() ||
       !mTextRectArray->IsOffsetInRange(aOffset)) &&
      (mLastCommitStringTextRectArray.isNothing() ||
       !mLastCommitStringTextRectArray->IsOffsetInRange(aOffset))) {
    
    return false;
  }

  
  
  
  if (mLastCommitStringTextRectArray.isSome() &&
      mLastCommitStringTextRectArray->IsOverlappingWith(aOffset, aLength)) {
    aUnionTextRect =
        mLastCommitStringTextRectArray->GetUnionRectAsFarAsPossible(
            aOffset, aLength, aRoundToExistingOffset);
  } else {
    aUnionTextRect.SetEmpty();
  }

  if (mTextRectArray.isSome() &&
      ((aRoundToExistingOffset && mTextRectArray->HasRects()) ||
       mTextRectArray->IsOverlappingWith(aOffset, aLength))) {
    aUnionTextRect =
        aUnionTextRect.Union(mTextRectArray->GetUnionRectAsFarAsPossible(
            aOffset, aLength, aRoundToExistingOffset));
  }

  if (!aOffset) {
    aUnionTextRect = aUnionTextRect.Union(mFirstCharRect);
  }
  if (mSelection.isSome() && mSelection->mHasRange) {
    if (aOffset <= mSelection->mAnchor &&
        mSelection->mAnchor < endOffset.value()) {
      aUnionTextRect =
          aUnionTextRect.Union(mSelection->mAnchorCharRects[eNextCharRect]);
    }
    if (mSelection->mAnchor && aOffset <= mSelection->mAnchor - 1 &&
        mSelection->mAnchor - 1 < endOffset.value()) {
      aUnionTextRect =
          aUnionTextRect.Union(mSelection->mAnchorCharRects[ePrevCharRect]);
    }
    if (aOffset <= mSelection->mFocus &&
        mSelection->mFocus < endOffset.value()) {
      aUnionTextRect =
          aUnionTextRect.Union(mSelection->mFocusCharRects[eNextCharRect]);
    }
    if (mSelection->mFocus && aOffset <= mSelection->mFocus - 1 &&
        mSelection->mFocus - 1 < endOffset.value()) {
      aUnionTextRect =
          aUnionTextRect.Union(mSelection->mFocusCharRects[ePrevCharRect]);
    }
  }

  return !aUnionTextRect.IsEmpty();
}

bool ContentCacheInParent::GetCaretRect(uint32_t aOffset,
                                        bool aRoundToExistingOffset,
                                        LayoutDeviceIntRect& aCaretRect) const {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} GetCaretRect(aOffset={}, aRoundToExistingOffset={}), "
              "mCaret={}, mTextRectArray={}, mSelection={}, mFirstCharRect={}",
              static_cast<const void*>(this), aOffset, aRoundToExistingOffset,
              mCaret, mTextRectArray, mSelection, mFirstCharRect);

  if (mCaret.isSome() && mCaret->mOffset == aOffset) {
    aCaretRect = mCaret->mRect;
    return true;
  }

  
  if (!GetTextRect(aOffset, aRoundToExistingOffset, aCaretRect)) {
    
    
    if (!aOffset ||
        !GetTextRect(aOffset - 1, aRoundToExistingOffset, aCaretRect)) {
      aCaretRect.SetEmpty();
      return false;
    }

    if (mSelection.isSome() && mSelection->mWritingMode.IsVertical()) {
      aCaretRect.MoveToY(aCaretRect.YMost());
    } else {
      
      aCaretRect.MoveToX(aCaretRect.XMost());
    }
  }

  
  
  
  if (mSelection.isSome() && mSelection->mWritingMode.IsVertical()) {
    aCaretRect.SetHeight(mCaret.isSome() ? mCaret->mRect.Height() : 1);
  } else {
    aCaretRect.SetWidth(mCaret.isSome() ? mCaret->mRect.Width() : 1);
  }
  return true;
}

bool ContentCacheInParent::OnCompositionEvent(
    const WidgetCompositionEvent& aCompositionEvent) {
  MOZ_LOG_FMT(
      sContentCacheLog, LogLevel::Info,
      "{} OnCompositionEvent(aCompositionEvent={{ "
      "mMessage={}, mData=\"{}\", mRanges->Length()={} }}), "
      "PendingEventsNeedingAck()={}, WidgetHasComposition()={}, "
      "mHandlingCompositions.Length()={}, HasPendingCommit()={}, "
      "mIsChildIgnoringCompositionEvents={}, mCommitStringByRequest={}",
      static_cast<const void*>(this), ToChar(aCompositionEvent.mMessage),
      PrintStringDetail(aCompositionEvent.mData,
                        PrintStringDetail::kMaxLengthForCompositionString),
      aCompositionEvent.mRanges ? aCompositionEvent.mRanges->Length() : 0,
      PendingEventsNeedingAck(), WidgetHasComposition(),
      mHandlingCompositions.Length(), HasPendingCommit(),
      mIsChildIgnoringCompositionEvents,
      static_cast<void*>(mCommitStringByRequest));

#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
  mDispatchedEventMessages.AppendElement(aCompositionEvent.mMessage);
#endif  

  
  
  if (!WidgetHasComposition()) {
    if (mCompositionStartInChild.isSome()) {
      
      
      
      
      mCompositionStart = mCompositionStartInChild;
    } else {
      mCompositionStart = Some(mSelection.isSome() && mSelection->mHasRange
                                   ? mSelection->StartOffset()
                                   : 0u);
    }
    MOZ_ASSERT(aCompositionEvent.mMessage == eCompositionStart);
    mHandlingCompositions.AppendElement(
        HandlingCompositionData(aCompositionEvent.mCompositionId));
  }

  mHandlingCompositions.LastElement().mSentCommitEvent =
      aCompositionEvent.CausesDOMCompositionEndEvent();
  MOZ_ASSERT(mHandlingCompositions.LastElement().mCompositionId ==
             aCompositionEvent.mCompositionId);

  if (!WidgetHasComposition()) {
    
    
    if (mHandlingCompositions.Length() == 1u) {
      mPendingCommitLength = aCompositionEvent.mData.Length();
    }
    MOZ_ASSERT(HasPendingCommit());
  } else if (aCompositionEvent.mMessage != eCompositionStart) {
    mHandlingCompositions.LastElement().mCompositionString =
        aCompositionEvent.mData;
  }

  
  
  
  
  
  
  
  if (mCommitStringByRequest) {
    if (aCompositionEvent.mMessage == eCompositionCommitAsIs) {
      *mCommitStringByRequest =
          mHandlingCompositions.LastElement().mCompositionString;
    } else {
      MOZ_ASSERT(aCompositionEvent.mMessage == eCompositionChange ||
                 aCompositionEvent.mMessage == eCompositionCommit);
      *mCommitStringByRequest = aCompositionEvent.mData;
    }
    
    
    
    if (!WidgetHasComposition()) {
      mHandlingCompositions.LastElement().mPendingEventsNeedingAck++;
    }
    return false;
  }

  mHandlingCompositions.LastElement().mPendingEventsNeedingAck++;
  return true;
}

void ContentCacheInParent::OnSelectionEvent(
    const WidgetSelectionEvent& aSelectionEvent) {
  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} OnSelectionEvent(aEvent={{ "
              "mMessage={}, mOffset={}, mLength={}, mDirection={}, "
              "mExpandToClusterBoundary={} }}), "
              "PendingEventsNeedingAck()={}, WidgetHasComposition()={}, "
              "mHandlingCompositions.Length()={}, HasPendingCommit()={}, "
              "mIsChildIgnoringCompositionEvents={}",
              static_cast<void*>(this), ToChar(aSelectionEvent.mMessage),
              aSelectionEvent.mOffset, aSelectionEvent.mLength,
              aSelectionEvent.mDirection,
              aSelectionEvent.mExpandToClusterBoundary,
              PendingEventsNeedingAck(), WidgetHasComposition(),
              mHandlingCompositions.Length(), HasPendingCommit(),
              mIsChildIgnoringCompositionEvents);

#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
  mDispatchedEventMessages.AppendElement(aSelectionEvent.mMessage);
#endif  

  mPendingSetSelectionEventNeedingAck++;
}

void ContentCacheInParent::OnContentCommandEvent(
    const WidgetContentCommandEvent& aContentCommandEvent) {
  MOZ_LOG_FMT(
      sContentCacheLog, LogLevel::Info,
      "{} OnContentCommandEvent(aEvent={{ "
      "mMessage={}, mString=\"{}\", mSelection={{ mReplaceSrcString=\"{}\" "
      "mOffset={}, mPreventSetSelection={} }}, mOnlyEnabledCheck={} }})",
      static_cast<void*>(this), ToChar(aContentCommandEvent.mMessage),
      
      
      ToString(aContentCommandEvent.mString),
      NS_ConvertUTF16toUTF8(aContentCommandEvent.mSelection.mReplaceSrcString),
      aContentCommandEvent.mSelection.mOffset,
      aContentCommandEvent.mSelection.mPreventSetSelection,
      aContentCommandEvent.mOnlyEnabledCheck);

  MOZ_ASSERT(!aContentCommandEvent.ShouldCheckEnabledOnly());

#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
  mDispatchedEventMessages.AppendElement(aContentCommandEvent.mMessage);
#endif  

  mPendingContentCommandEventNeedingAck++;
}

void ContentCacheInParent::OnEventNeedingAckHandled(nsIWidget* aWidget,
                                                    EventMessage aMessage,
                                                    uint32_t aCompositionId) {
  
  

  const bool isCompositionEvent = [&]() {
    switch (aMessage) {
      case eCompositionStart:
      case eCompositionEnd:
      case eCompositionChange:
      case eCompositionCommitAsIs:
      case eCompositionCommit:
      case eCompositionCommitRequestHandled:
        return true;
      case eSetSelection:
      case eContentCommandCut:
      case eContentCommandCopy:
      case eContentCommandPaste:
      case eContentCommandDelete:
      case eContentCommandUndo:
      case eContentCommandRedo:
      case eContentCommandInsertText:
      case eContentCommandReplaceText:
        return false;
      default:
        NS_ASSERTION(
            false, fmt::format(
                       "{} message is NOT expected in OnEventNeedingAckHandled",
                       ToChar(aMessage))
                       .c_str());
        return false;
    }
  }();

  HandlingCompositionData* handlingCompositionData =
      isCompositionEvent ? GetHandlingCompositionData(aCompositionId) : nullptr;

  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} OnEventNeedingAckHandled(aWidget={}, aMessage={}, "
              "aCompositionId={}), PendingEventsNeedingAck()={}, "
              "WidgetHasComposition()={}, mHandlingCompositions.Length()={}, "
              "HasPendingCommit()={}, mIsChildIgnoringCompositionEvents={}, "
              "handlingCompositionData={}",
              static_cast<void*>(this), static_cast<void*>(aWidget),
              ToChar(aMessage), aCompositionId, PendingEventsNeedingAck(),
              WidgetHasComposition(), mHandlingCompositions.Length(),
              HasPendingCommit(), mIsChildIgnoringCompositionEvents,
              static_cast<void*>(handlingCompositionData));

  
  
  if (NS_WARN_IF(isCompositionEvent && !handlingCompositionData)) {
    return;
  }

#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
  mReceivedEventMessages.AppendElement(aMessage);
#endif  

  const bool isCommittedInChild =
      
      aMessage == eCompositionCommitRequestHandled ||
      
      (!mIsChildIgnoringCompositionEvents &&
       WidgetCompositionEvent::IsFollowedByCompositionEnd(aMessage));
  const bool hasPendingCommit = HasPendingCommit();

  if (isCommittedInChild) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
    if (mHandlingCompositions.Length() == 1u) {
      RemoveUnnecessaryEventMessageLog();
    }

    if (NS_WARN_IF(aMessage != eCompositionCommitRequestHandled &&
                   !handlingCompositionData->mSentCommitEvent)) {
      nsPrintfCString info(
          "\nReceived unexpected commit event message (%s) which we've "
          "not sent yet\n\n",
          ToChar(aMessage));
      AppendEventMessageLog(info);
      CrashReporter::AppendAppNotesToCrashReport(info);
      MOZ_DIAGNOSTIC_ASSERT(
          false,
          "Received unexpected commit event which has not been sent yet");
    }
#endif  

    
    
    size_t numberOfOutdatedCompositions = 1u;
    for (auto& data : mHandlingCompositions) {
      if (&data == handlingCompositionData) {
        if (
            
            
            
            
            
            !data.mSentCommitEvent &&
            
            
            
            
            data.mPendingEventsNeedingAck >= 1u) {
          MOZ_LOG_FMT(
              sContentCacheLog, LogLevel::Debug,
              "    NOTE: BrowserParent has {} pending composition messages for "
              "the handling composition, but before they are handled in the "
              "remote process, the active composition is commited by a "
              "request.  OnEventNeedingAckHandled() calls for them will be "
              "ignored",
              data.mPendingEventsNeedingAck);
        }
        break;
      }
      if (MOZ_UNLIKELY(data.mPendingEventsNeedingAck)) {
        MOZ_LOG_FMT(
            sContentCacheLog, LogLevel::Warning,
            "    BrowserParent has {} pending composition messages for an "
            "older composition than the handling composition, but it'll be "
            "removed because newer composition gets comitted in the remote "
            "process",
            data.mPendingEventsNeedingAck);
      }
      numberOfOutdatedCompositions++;
    }
    mHandlingCompositions.RemoveElementsAt(0u, numberOfOutdatedCompositions);
    handlingCompositionData = nullptr;

    
    
    
    
    mPendingCommitLength = 0;
  }

  if (WidgetCompositionEvent::IsFollowedByCompositionEnd(aMessage)) {
    
    
    mIsChildIgnoringCompositionEvents = false;

#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
    if (NS_WARN_IF(!hasPendingCommit)) {
      nsPrintfCString info(
          "\nThere is no pending comment events but received "
          "%s message from the remote child\n\n",
          ToChar(aMessage));
      AppendEventMessageLog(info);
      CrashReporter::AppendAppNotesToCrashReport(info);
      MOZ_DIAGNOSTIC_ASSERT(
          false,
          "No pending commit events but received unexpected commit event");
    }
#endif  
  } else if (aMessage == eCompositionCommitRequestHandled && hasPendingCommit) {
    
    
    
    
    mIsChildIgnoringCompositionEvents = true;
  }

  
  
  if (mHandlingCompositions.IsEmpty()) {
    mCompositionStart.reset();
  }

  if (handlingCompositionData) {
    if (NS_WARN_IF(!handlingCompositionData->mPendingEventsNeedingAck)) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
      nsPrintfCString info(
          "\nThere is no pending events but received %s "
          "message from the remote child\n\n",
          ToChar(aMessage));
      AppendEventMessageLog(info);
      CrashReporter::AppendAppNotesToCrashReport(info);
      MOZ_DIAGNOSTIC_ASSERT(
          false, "No pending event message but received unexpected event");
#endif  
    } else {
      handlingCompositionData->mPendingEventsNeedingAck--;
    }
  } else if (aMessage == eSetSelection) {
    if (NS_WARN_IF(!mPendingSetSelectionEventNeedingAck)) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
      nsAutoCString info(
          "\nThere is no pending set selection events but received from the "
          "remote child\n\n");
      AppendEventMessageLog(info);
      CrashReporter::AppendAppNotesToCrashReport(info);
      MOZ_DIAGNOSTIC_ASSERT(
          false, "No pending event message but received unexpected event");
#endif  
    } else {
      mPendingSetSelectionEventNeedingAck--;
    }
  } else if (aMessage >= eContentCommandEventFirst &&
             aMessage <= eContentCommandEventLast) {
    if (NS_WARN_IF(!mPendingContentCommandEventNeedingAck)) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED && !defined(FUZZING_SNAPSHOT)
      nsAutoCString info(
          "\nThere is no pending content command events but received from the "
          "remote child\n\n");
      AppendEventMessageLog(info);
      CrashReporter::AppendAppNotesToCrashReport(info);
      MOZ_DIAGNOSTIC_ASSERT(
          false, "No pending event message but received unexpected event");
#endif  
    } else {
      mPendingContentCommandEventNeedingAck--;
    }
  }

  if (!PendingEventsNeedingAck()) {
    FlushPendingNotifications(aWidget);
  }
}

bool ContentCacheInParent::RequestIMEToCommitComposition(
    nsIWidget* aWidget, bool aCancel, uint32_t aCompositionId,
    nsAString& aCommittedString) {
  HandlingCompositionData* const handlingCompositionData =
      GetHandlingCompositionData(aCompositionId);

  MOZ_LOG_FMT(sContentCacheLog, LogLevel::Info,
              "{} RequestToCommitComposition(aWidget={}, aCancel={}, "
              "aCompositionId={}), mHandlingCompositions.Length()={}, "
              "HasPendingCommit()={}, mIsChildIgnoringCompositionEvents={}, "
              "IMEStateManager::DoesBrowserParentHaveIMEFocus(&mBrowserParent)="
              "{}, WidgetHasComposition()={}, mCommitStringByRequest={}, "
              "handlingCompositionData={}",
              static_cast<void*>(this), static_cast<void*>(aWidget), aCancel,
              aCompositionId, mHandlingCompositions.Length(),
              HasPendingCommit(), mIsChildIgnoringCompositionEvents,
              IMEStateManager::DoesBrowserParentHaveIMEFocus(&mBrowserParent),
              WidgetHasComposition(),
              static_cast<void*>(mCommitStringByRequest),
              static_cast<void*>(handlingCompositionData));

  MOZ_ASSERT(!mCommitStringByRequest);

  
  
  if (NS_WARN_IF(!handlingCompositionData)) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::eToUnknownCompositionReceived);
#endif  
    return false;
  }

  
  
  
  
  if (handlingCompositionData != &mHandlingCompositions.LastElement()) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::eToOldCompositionReceived);
#endif  
    return false;
  }

  
  
  
  
  
  
  
  
  
  if (handlingCompositionData->mSentCommitEvent) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::eToCommittedCompositionReceived);
#endif  
    return false;
  }

  
  
  if (!IMEStateManager::DoesBrowserParentHaveIMEFocus(&mBrowserParent)) {
    
    
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::eReceivedAfterBrowserParentBlur);
#endif  
    aCommittedString = handlingCompositionData->mCompositionString;
    
    
    
    
    handlingCompositionData->mPendingEventsNeedingAck++;
    return true;
  }

  RefPtr<TextComposition> composition =
      IMEStateManager::GetTextCompositionFor(aWidget);
  if (NS_WARN_IF(!composition)) {
    MOZ_LOG_FMT(sContentCacheLog, LogLevel::Warning,
                "  {} RequestToCommitComposition(), "
                "does nothing due to no composition",
                static_cast<void*>(this));
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::eReceivedButNoTextComposition);
#endif  
    return false;
  }

  
  
  
  
  
  
  if (NS_WARN_IF(composition->Id() != aCompositionId)) {
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::
            eReceivedButForDifferentTextComposition);
#endif  
    return false;
  }

  mCommitStringByRequest = &aCommittedString;

  
  
  
  
  
  composition->RequestToCommit(aWidget, aCancel);

  mCommitStringByRequest = nullptr;

  MOZ_LOG_FMT(
      sContentCacheLog, LogLevel::Info,
      "  {} RequestToCommitComposition(), "
      "WidgetHasComposition()={}, the composition {} committed synchronously",
      static_cast<void*>(this), WidgetHasComposition(),
      composition->Destroyed() ? "WAS" : "has NOT been");

  if (!composition->Destroyed()) {
    
    
    
    
    
    
    
    
    
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
    mRequestIMEToCommitCompositionResults.AppendElement(
        RequestIMEToCommitCompositionResult::eHandledAsynchronously);
#endif  
    return false;
  }

  
  
  
  
  
  
#if MOZ_DIAGNOSTIC_ASSERT_ENABLED
  mRequestIMEToCommitCompositionResults.AppendElement(
      RequestIMEToCommitCompositionResult::eHandledSynchronously);
#endif  
  return true;
}

void ContentCacheInParent::MaybeNotifyIME(
    nsIWidget& aWidget, const IMENotification& aNotification) {
  MOZ_ASSERT(aNotification.mMessage == NOTIFY_IME_OF_CONTENT_CHANGE ||
             aNotification.mMessage == NOTIFY_IME_OF_COMPOSITION_EVENT_HANDLED);
  const IMENotification requestedNotification =
      aNotification.GetRequestedNotification(
          aWidget.IMENotificationRequestsRef());
  if (requestedNotification.mMessage == NOTIFY_IME_OF_NOTHING) {
    return;
  }

  if (!PendingEventsNeedingAck()) {
    IMEStateManager::NotifyIME(requestedNotification, &aWidget,
                               &mBrowserParent);
    return;
  }

  if (requestedNotification.mMessage == NOTIFY_IME_OF_CONTENT_CHANGE) {
    mPendingContentChange.MergeWith(requestedNotification);
  } else {
    mPendingCompositionUpdate.MergeWith(requestedNotification);
  }
}

void ContentCacheInParent::FlushPendingNotifications(nsIWidget* aWidget) {
  MOZ_ASSERT(!PendingEventsNeedingAck());

  
  
  if (!aWidget) {
    return;
  }

  
  
  const bool pendingEventNeedingAckIncremented =
      !mHandlingCompositions.IsEmpty();
  if (pendingEventNeedingAckIncremented) {
    mHandlingCompositions.LastElement().mPendingEventsNeedingAck++;
  }

  nsCOMPtr<nsIWidget> widget = aWidget;

  if (mPendingContentChange.HasNotification()) {
    IMENotification notification(mPendingContentChange);
    if (!widget->Destroyed()) {
      mPendingContentChange.Clear();
      IMEStateManager::NotifyIME(notification, widget, &mBrowserParent);
    }
  }

  
  
  if (mPendingCompositionUpdate.HasNotification()) {
    IMENotification notification(mPendingCompositionUpdate);
    if (!widget->Destroyed()) {
      mPendingCompositionUpdate.Clear();
      IMEStateManager::NotifyIME(notification, widget, &mBrowserParent);
    }
  }

  
  if (!mHandlingCompositions.IsEmpty() && pendingEventNeedingAckIncremented &&
      mHandlingCompositions.LastElement().mPendingEventsNeedingAck) {
    mHandlingCompositions.LastElement().mPendingEventsNeedingAck--;
  }

  if (!PendingEventsNeedingAck() && !widget->Destroyed() &&
      (mPendingContentChange.HasNotification() ||
       mPendingCompositionUpdate.HasNotification())) {
    FlushPendingNotifications(widget);
  }
}

#if MOZ_DIAGNOSTIC_ASSERT_ENABLED

void ContentCacheInParent::RemoveUnnecessaryEventMessageLog() {
  bool foundLastCompositionStart = false;
  for (size_t i = mDispatchedEventMessages.Length(); i > 1; i--) {
    if (mDispatchedEventMessages[i - 1] != eCompositionStart) {
      continue;
    }
    if (!foundLastCompositionStart) {
      
      foundLastCompositionStart = true;
      continue;
    }
    
    mDispatchedEventMessages.RemoveElementsAt(0, i - 1);
    break;
  }
  uint32_t numberOfCompositionCommitRequestHandled = 0;
  foundLastCompositionStart = false;
  for (size_t i = mReceivedEventMessages.Length(); i > 1; i--) {
    if (mReceivedEventMessages[i - 1] == eCompositionCommitRequestHandled) {
      numberOfCompositionCommitRequestHandled++;
    }
    if (mReceivedEventMessages[i - 1] != eCompositionStart) {
      continue;
    }
    if (!foundLastCompositionStart) {
      
      foundLastCompositionStart = true;
      continue;
    }
    
    mReceivedEventMessages.RemoveElementsAt(0, i - 1);
    break;
  }

  if (!numberOfCompositionCommitRequestHandled) {
    
    
    
    mRequestIMEToCommitCompositionResults.Clear();
  } else {
    
    
    
    
    for (size_t i = mRequestIMEToCommitCompositionResults.Length(); i > 1;
         i--) {
      if (mRequestIMEToCommitCompositionResults[i - 1] ==
              RequestIMEToCommitCompositionResult::
                  eReceivedAfterBrowserParentBlur ||
          mRequestIMEToCommitCompositionResults[i - 1] ==
              RequestIMEToCommitCompositionResult::eHandledSynchronously) {
        --numberOfCompositionCommitRequestHandled;
        if (!numberOfCompositionCommitRequestHandled) {
          mRequestIMEToCommitCompositionResults.RemoveElementsAt(0, i - 1);
          break;
        }
      }
    }
  }
}

void ContentCacheInParent::AppendEventMessageLog(nsACString& aLog) const {
  aLog.AppendLiteral("Dispatched Event Message Log:\n");
  for (EventMessage message : mDispatchedEventMessages) {
    aLog.AppendLiteral("  ");
    aLog.Append(ToChar(message));
    aLog.AppendLiteral("\n");
  }
  aLog.AppendLiteral("\nReceived Event Message Log:\n");
  for (EventMessage message : mReceivedEventMessages) {
    aLog.AppendLiteral("  ");
    aLog.Append(ToChar(message));
    aLog.AppendLiteral("\n");
  }
  aLog.AppendLiteral("\nResult of RequestIMEToCommitComposition():\n");
  for (RequestIMEToCommitCompositionResult result :
       mRequestIMEToCommitCompositionResults) {
    aLog.AppendLiteral("  ");
    aLog.Append(ToReadableText(result));
    aLog.AppendLiteral("\n");
  }
  aLog.AppendLiteral("\n");
}

#endif  





ContentCache::Selection::Selection(
    const WidgetQueryContentEvent& aQuerySelectedTextEvent)
    : mAnchor(UINT32_MAX),
      mFocus(UINT32_MAX),
      mWritingMode(aQuerySelectedTextEvent.mReply->WritingModeRef()),
      mHasRange(aQuerySelectedTextEvent.mReply->mOffsetAndData.isSome()) {
  MOZ_ASSERT(aQuerySelectedTextEvent.mMessage == eQuerySelectedText);
  MOZ_ASSERT(aQuerySelectedTextEvent.Succeeded());
  if (mHasRange) {
    mAnchor = aQuerySelectedTextEvent.mReply->AnchorOffset();
    mFocus = aQuerySelectedTextEvent.mReply->FocusOffset();
  }
}

std::string format_as(const ContentCache::Selection& aSelection) {
  std::string result = "{ ";
  if (aSelection.mHasRange) {
    result +=
        fmt::format("{}, mWritingMode={}, ",
                    aSelection.IsCollapsed()
                        ? fmt::format("mAnchor=mFocus={}", aSelection.mAnchor)
                        : fmt::format("mAnchor={}, mFocus={}",
                                      aSelection.mAnchor, aSelection.mFocus),
                    aSelection.mWritingMode);
  } else {
    result += "HasRange()=false, ";
  }
  if (aSelection.HasRects()) {
    if (aSelection.mAnchor > 0) {
      result +=
          fmt::format("mAnchorCharRects[ePrevCharRect]={}, ",
                      aSelection.mAnchorCharRects[ContentCache::ePrevCharRect]);
    }
    result +=
        fmt::format("mAnchorCharRects[eNextCharRect]={}",
                    aSelection.mAnchorCharRects[ContentCache::eNextCharRect]);
    if (aSelection.mFocus > 0) {
      result +=
          fmt::format("mFocusCharRects[ePrevCharRect]={}, ",
                      aSelection.mFocusCharRects[ContentCache::ePrevCharRect]);
    }
    result +=
        fmt::format("mFocusCharRects[eNextCharRect]={}, mRect={}",
                    aSelection.mFocusCharRects[ContentCache::eNextCharRect],
                    aSelection.mRect);
    if (aSelection.mHasRange) {
      result += ", ";
    }
  }
  if (aSelection.mHasRange) {
    result += fmt::format(
        "Reversed()={}, {}, Length()={}", aSelection.Reversed(),
        aSelection.IsCollapsed()
            ? fmt::format("StartOffset()=EndOffset()={}",
                          aSelection.StartOffset())
            : fmt::format("StartOffset()={}, EndOffset()={}",
                          aSelection.StartOffset(), aSelection.EndOffset()),
        aSelection.Length());
  }
  return result;
}





std::string format_as(const ContentCache::Caret& aCaret) {
  return fmt::format(
      "{{ mOffset={}{} }}", aCaret.mOffset,
      aCaret.HasRect() ? fmt::format(", mRect={}", aCaret.mRect) : "");
}





LayoutDeviceIntRect ContentCache::TextRectArray::GetRect(
    uint32_t aOffset) const {
  LayoutDeviceIntRect rect;
  if (IsOffsetInRange(aOffset)) {
    rect = mRects[aOffset - mStart];
  }
  return rect;
}

LayoutDeviceIntRect ContentCache::TextRectArray::GetUnionRect(
    uint32_t aOffset, uint32_t aLength) const {
  LayoutDeviceIntRect rect;
  if (!IsRangeCompletelyInRange(aOffset, aLength)) {
    return rect;
  }
  for (uint32_t i = 0; i < aLength; i++) {
    rect = rect.Union(mRects[aOffset - mStart + i]);
  }
  return rect;
}

LayoutDeviceIntRect ContentCache::TextRectArray::GetUnionRectAsFarAsPossible(
    uint32_t aOffset, uint32_t aLength, bool aRoundToExistingOffset) const {
  LayoutDeviceIntRect rect;
  if (!HasRects() ||
      (!aRoundToExistingOffset && !IsOverlappingWith(aOffset, aLength))) {
    return rect;
  }
  uint32_t startOffset = std::max(aOffset, mStart);
  if (aRoundToExistingOffset && startOffset >= EndOffset()) {
    startOffset = EndOffset() - 1;
  }
  uint32_t endOffset = std::min(aOffset + aLength, EndOffset());
  if (aRoundToExistingOffset && endOffset < mStart + 1) {
    endOffset = mStart + 1;
  }
  if (NS_WARN_IF(endOffset < startOffset)) {
    return rect;
  }
  for (uint32_t i = 0; i < endOffset - startOffset; i++) {
    rect = rect.Union(mRects[startOffset - mStart + i]);
  }
  return rect;
}

std::string format_as(const ContentCache::TextRectArray& aTextRectArray) {
  const auto FormatRects = [](const ContentCache::RectArray& aArray) {
    static constexpr uint32_t kMaxPrintRects = 4;
    const uint32_t kFirstHalf = aArray.Length() <= kMaxPrintRects
                                    ? UINT32_MAX
                                    : (kMaxPrintRects + 1) / 2;
    const uint32_t kSecondHalf =
        aArray.Length() <= kMaxPrintRects ? 0 : kMaxPrintRects / 2;
    std::string result;
    for (uint32_t i = 0; i < aArray.Length(); i++) {
      if (i > 0) {
        result += ", ";
      }
      result += ToString(aArray[i]);
      if (i + 1 == kFirstHalf) {
        result += " ...";
        i = aArray.Length() - kSecondHalf - 1;
      }
    }
    return result;
  };
  return fmt::format(
      "{{ mStart={}, mRects={{ Length={}{} }} }}", aTextRectArray.mStart,
      aTextRectArray.Length(),
      aTextRectArray.HasRects()
          ? fmt::format(", Elements()=[{}]", FormatRects(aTextRectArray.mRects))
          : "");
}

}  
