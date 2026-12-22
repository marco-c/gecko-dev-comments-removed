





#include "PaintTimingInfo.h"

#include "Performance.h"

namespace mozilla::dom {

DOMHighResTimeStamp PaintTimingInfo::PaintTime(
    Performance* aPerformance) const {
  return aPerformance->GetReducedTimePrecisionDOMHighRes(
      mRenderingUpdateEndTime);
}

Nullable<DOMHighResTimeStamp> PaintTimingInfo::GetPresentationTime(
    Performance* aPerformance) const {
  if (mPresentationTime.IsNull()) {
    return nullptr;
  }
  return aPerformance->GetReducedTimePrecisionDOMHighRes(mPresentationTime);
}

DOMHighResTimeStamp PaintTimingInfo::DefaultPaintTimestamp(
    Performance* aPerformance) const {
  return aPerformance->GetReducedTimePrecisionDOMHighRes(
      RawDefaultPaintTimestamp());
}

}  
