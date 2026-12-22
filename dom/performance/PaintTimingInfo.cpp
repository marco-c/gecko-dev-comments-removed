





#include "PaintTimingInfo.h"

#include <cmath>

#include "Performance.h"

namespace mozilla::dom {

DOMHighResTimeStamp PaintTimingInfo::PaintTime(
    Performance* aPerformance) const {
  return aPerformance->GetReducedTimePrecisionDOMHighRes(
      mRenderingUpdateEndTime);
}

Maybe<DOMHighResTimeStamp> PaintTimingInfo::CoarsenedPresentationTime(
    Performance* aPerformance) const {
  if (mPresentationTime.IsNull()) {
    return Nothing();
  }
  DOMHighResTimeStamp time =
      aPerformance->GetDOMTiming()->TimeStampToDOMHighRes(mPresentationTime);

  
  
  
  
  
  
  
  if (!aPerformance->CrossOriginIsolated()) {
    constexpr double kCoarseningMs = 4.0;
    time = std::ceil(time / kCoarseningMs) * kCoarseningMs;
  }
  return Some(time);
}

Nullable<DOMHighResTimeStamp> PaintTimingInfo::GetPresentationTime(
    Performance* aPerformance) const {
  Maybe<DOMHighResTimeStamp> time = CoarsenedPresentationTime(aPerformance);
  if (!time) {
    return nullptr;
  }
  return aPerformance->ReduceTimePrecision(*time);
}

DOMHighResTimeStamp PaintTimingInfo::DefaultPaintTimestamp(
    Performance* aPerformance) const {
  Nullable<DOMHighResTimeStamp> presentationTime =
      GetPresentationTime(aPerformance);
  return presentationTime.IsNull() ? PaintTime(aPerformance)
                                   : presentationTime.Value();
}

}  
