





#ifndef mozilla_dom_PaintTimingInfo_h
#define mozilla_dom_PaintTimingInfo_h

#include "mozilla/TimeStamp.h"
#include "mozilla/dom/Nullable.h"
#include "nsDOMNavigationTiming.h"
#include "nsISupportsImpl.h"

namespace mozilla::dom {

class Performance;





class PaintTimingInfo final {
 public:
  NS_INLINE_DECL_REFCOUNTING(PaintTimingInfo)

  explicit PaintTimingInfo(const TimeStamp& aRenderingUpdateEndTime)
      : mRenderingUpdateEndTime(aRenderingUpdateEndTime) {}

  const TimeStamp& RenderingUpdateEndTime() const {
    return mRenderingUpdateEndTime;
  }

  
  const TimeStamp& PresentationTime() const { return mPresentationTime; }

  
  const TimeStamp& RawDefaultPaintTimestamp() const {
    return mPresentationTime.IsNull() ? mRenderingUpdateEndTime
                                      : mPresentationTime;
  }

  
  
  DOMHighResTimeStamp PaintTime(Performance* aPerformance) const;
  
  Nullable<DOMHighResTimeStamp> GetPresentationTime(
      Performance* aPerformance) const;
  DOMHighResTimeStamp DefaultPaintTimestamp(Performance* aPerformance) const;

 private:
  ~PaintTimingInfo() = default;

  const TimeStamp mRenderingUpdateEndTime;
  TimeStamp mPresentationTime;
};

}  

#endif  
