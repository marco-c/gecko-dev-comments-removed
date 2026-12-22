





#ifndef mozilla_dom_PerformanceContainerTiming_h_
#define mozilla_dom_PerformanceContainerTiming_h_

#include "mozilla/dom/DOMRect.h"
#include "mozilla/dom/Element.h"
#include "mozilla/dom/PaintTimingInfo.h"
#include "mozilla/dom/PerformanceContainerTimingBinding.h"
#include "mozilla/dom/PerformanceEntry.h"
#include "nsCycleCollectionParticipant.h"

class nsIFrame;
class nsGenericHTMLElement;

namespace mozilla::dom {

class PerformanceMainThread;

inline constexpr nsLiteralString kContainerTimingName = u"container"_ns;

struct ContainerTimingHelpers final {
  
  
  
  static void MaybeProcessPaintForContainer(nsIContent* aPaintedContent,
                                            nsIFrame* aPaintedFrame,
                                            const nsRect& aPaintRect);

  
  
  
  static void DropRecordForContainerRoot(Element* aContainerRoot);
};


class PerformanceContainerTiming final : public PerformanceEntry {
 public:
  NS_DECL_ISUPPORTS_INHERITED

  NS_DECL_CYCLE_COLLECTION_CLASS_INHERITED(PerformanceContainerTiming,
                                           PerformanceEntry)

  PerformanceContainerTiming(PerformanceMainThread* aPerformance,
                             Element* aContainerRoot,
                             const nsAString& aIdentifier,
                             const nsRect& aIntersectionRect, uint64_t aSize,
                             PaintTimingInfo* aFirstPaintTimingInfo,
                             PaintTimingInfo* aPaintTimingInfo,
                             Element* aLastPaintedElement);

  JSObject* WrapObject(JSContext* aCx,
                       JS::Handle<JSObject*> aGivenProto) override;

  void GetIdentifier(nsAString& aIdentifier) const {
    aIdentifier = mIdentifier;
  }

  already_AddRefed<DOMRectReadOnly> IntersectionRect() const;

  unsigned long long Size() const { return mSize; }

  DOMHighResTimeStamp FirstRenderTime() const;

  DOMHighResTimeStamp StartTime() const override;

  DOMHighResTimeStamp PaintTime() const;
  Nullable<DOMHighResTimeStamp> GetPresentationTime() const;

  PaintTimingInfo* GetPaintTimingInfo() const override {
    return mPaintTimingInfo;
  }

  Element* GetLastPaintedElement() const;

  nsGenericHTMLElement* GetRootElement() const;

 private:
  ~PerformanceContainerTiming() = default;

  RefPtr<PerformanceMainThread> mPerformance;

  nsWeakPtr mContainerElement;
  nsWeakPtr mLastPaintedElement;

  nsString mIdentifier;

  nsRect mIntersectionRect;
  
  mutable RefPtr<DOMRectReadOnly> mIntersectionRectObject;
  uint64_t mSize;

  const RefPtr<PaintTimingInfo> mFirstPaintTimingInfo;
  const RefPtr<PaintTimingInfo> mPaintTimingInfo;
};

}  

#endif  
