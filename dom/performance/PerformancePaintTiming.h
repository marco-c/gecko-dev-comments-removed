



#ifndef mozilla_dom_PerformancePaintTiming_h_
#define mozilla_dom_PerformancePaintTiming_h_

#include "mozilla/dom/PaintTimingInfo.h"
#include "mozilla/dom/PerformanceEntry.h"
#include "mozilla/dom/PerformancePaintTimingBinding.h"

namespace mozilla::dom {

class Performance;






class PerformancePaintTiming final : public PerformanceEntry {
 public:
  PerformancePaintTiming(Performance* aPerformance, const nsAString& aName,
                         PaintTimingInfo* aPaintTimingInfo);

  NS_DECL_ISUPPORTS_INHERITED

  NS_DECL_CYCLE_COLLECTION_CLASS_INHERITED(PerformancePaintTiming,
                                           PerformanceEntry)

  JSObject* WrapObject(JSContext* aCx,
                       JS::Handle<JSObject*> aGivenProto) override;

  DOMHighResTimeStamp StartTime() const override;
  DOMHighResTimeStamp PaintTime() const {
    return mPaintTimingInfo->PaintTime(mPerformance);
  }
  Nullable<DOMHighResTimeStamp> GetPresentationTime() const {
    return mPaintTimingInfo->GetPresentationTime(mPerformance);
  }

  PaintTimingInfo* GetPaintTimingInfo() const override {
    return mPaintTimingInfo;
  }

  size_t SizeOfIncludingThis(
      mozilla::MallocSizeOf aMallocSizeOf) const override;

 private:
  ~PerformancePaintTiming();
  RefPtr<Performance> mPerformance;

  const RefPtr<PaintTimingInfo> mPaintTimingInfo;
};

}  

#endif 
