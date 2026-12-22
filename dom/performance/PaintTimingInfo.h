





#ifndef mozilla_dom_PaintTimingInfo_h
#define mozilla_dom_PaintTimingInfo_h

#include "mozilla/Maybe.h"
#include "mozilla/TimeStamp.h"
#include "mozilla/dom/Nullable.h"
#include "mozilla/layers/LayersTypes.h"
#include "nsDOMNavigationTiming.h"
#include "nsISupportsImpl.h"

namespace mozilla::dom {

class Performance;





class PaintTimingInfo final {
 public:
  NS_INLINE_DECL_REFCOUNTING(PaintTimingInfo)

  
  PaintTimingInfo(const TimeStamp& aRenderingUpdateEndTime,
                  layers::TransactionId aTransactionId)
      : mRenderingUpdateEndTime(aRenderingUpdateEndTime),
        mTransactionId(aTransactionId) {}

  const TimeStamp& RenderingUpdateEndTime() const {
    return mRenderingUpdateEndTime;
  }

  layers::TransactionId TransactionId() const { return mTransactionId; }

  bool HasPresentationFeedback() const { return mHasPresentationFeedback; }

  
  
  
  void SetPresentationFeedback(const TimeStamp& aPresentationTime) {
    if (mHasPresentationFeedback) {
      return;
    }
    mHasPresentationFeedback = true;
    mPresentationTime = aPresentationTime;
  }

  
  
  DOMHighResTimeStamp PaintTime(Performance* aPerformance) const;
  
  Nullable<DOMHighResTimeStamp> GetPresentationTime(
      Performance* aPerformance) const;
  
  DOMHighResTimeStamp DefaultPaintTimestamp(Performance* aPerformance) const;

  
  
  
  Maybe<DOMHighResTimeStamp> CoarsenedPresentationTime(
      Performance* aPerformance) const;

 private:
  ~PaintTimingInfo() = default;

  const TimeStamp mRenderingUpdateEndTime;
  const layers::TransactionId mTransactionId;
  TimeStamp mPresentationTime;
  bool mHasPresentationFeedback = false;
};

}  

#endif  
