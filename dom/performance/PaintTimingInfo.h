





#ifndef mozilla_dom_PaintTimingInfo_h
#define mozilla_dom_PaintTimingInfo_h

#include "mozilla/TimeStamp.h"
#include "nsISupportsImpl.h"

namespace mozilla::dom {





class PaintTimingInfo final {
 public:
  NS_INLINE_DECL_REFCOUNTING(PaintTimingInfo)

  explicit PaintTimingInfo(const TimeStamp& aRenderingUpdateEndTime)
      : mRenderingUpdateEndTime(aRenderingUpdateEndTime) {}

  const TimeStamp& RenderingUpdateEndTime() const {
    return mRenderingUpdateEndTime;
  }

 private:
  ~PaintTimingInfo() = default;

  const TimeStamp mRenderingUpdateEndTime;
};

}  

#endif  
