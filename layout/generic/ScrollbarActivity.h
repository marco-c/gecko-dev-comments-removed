



#ifndef ScrollbarActivity_h_
#define ScrollbarActivity_h_

#include "mozilla/Assertions.h"
#include "nsCOMPtr.h"
#include "nsIDOMEventListener.h"
#include "nsITimer.h"

class nsIScrollbarMediator;
class nsScrollbarFrame;

namespace mozilla::layout {




































class ScrollbarActivity final : public nsIDOMEventListener {
 public:
  explicit ScrollbarActivity(nsIScrollbarMediator* aScrollableFrame)
      : mScrollableFrame(aScrollableFrame) {
    MOZ_ASSERT(mScrollableFrame);
  }

  NS_DECL_ISUPPORTS
  NS_DECL_NSIDOMEVENTLISTENER

  void Destroy();

  void ActivityOccurred();
  void ActivityStarted();
  void ActivityStopped();

  void UpdateScrollbar(nsScrollbarFrame&) const;
  static void ResetScrollbar(nsScrollbarFrame&);

  bool IsActive() const { return mNestedActivityCounter; }

 protected:
  virtual ~ScrollbarActivity() = default;

  void StartFadeTimer();
  void CancelFadeTimer();
  void BeginFade();

  void StartListeningForScrollAreaEvents();
  void StopListeningForScrollAreaEvents();

  nsIScrollbarMediator* const mScrollableFrame;
  nsCOMPtr<nsITimer> mFadeTimer;
  uint32_t mNestedActivityCounter = 0;
  
  bool mScrollbarEffectivelyVisible = false;
  bool mListeningForScrollAreaEvents = false;
};

}  

#endif 
