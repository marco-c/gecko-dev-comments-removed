



#ifndef mozilla_glean_RateStandalone_h
#define mozilla_glean_RateStandalone_h

#include <cstdint>  

namespace mozilla::glean::impl {

class RateStandalone {
 public:
  constexpr explicit RateStandalone(uint32_t aId) : mId(aId) {}

  




  void AddToNumerator(uint32_t aAmount = 1) const;

  




  void AddToDenominator(uint32_t aAmount = 1) const;

 protected:
  const uint32_t mId;
};

}  

#endif 
