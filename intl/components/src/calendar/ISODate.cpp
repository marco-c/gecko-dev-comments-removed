



#include "mozilla/Assertions.h"
#include "mozilla/intl/calendar/ISODate.h"

#include <stdint.h>

namespace mozilla::intl::calendar {





















static constexpr int32_t FromYearMonthDay(int32_t year, uint32_t month,
                                          uint32_t day) {
  
  
  
  constexpr uint32_t cycleInYears = 400;
  constexpr uint32_t cycleInDays = cycleInYears * 365 + (cycleInYears / 4) -
                                   (cycleInYears / 100) + (cycleInYears / 400);
  static_assert(cycleInDays == 146097, "Wrong calculation of cycleInDays.");

  
  constexpr uint32_t rataDie1970Jan1 = 719468;

  
  
  constexpr uint32_t s = 14700;
  constexpr uint32_t K = rataDie1970Jan1 + s * cycleInDays;
  constexpr uint32_t L = s * cycleInYears;

  
  
  MOZ_ASSERT(-5'800'000 <= year && year <= 5'800'000);
  MOZ_ASSERT(1 <= month && month <= 12);

  
  uint32_t J = month <= 2;
  uint32_t Y = (uint32_t(year) + L) - J;
  uint32_t M = J ? month + 12 : month;
  uint32_t D = day - 1;
  uint32_t C = Y / 100;

  
  uint32_t y_star = 365 * Y + Y / 4 - C + C / 4;
  uint32_t m_star = (979 * M - 2919) / 32;
  uint32_t N = y_star + m_star + D;

  
  int32_t N_U = int32_t(N - K);

  return N_U;
}

int32_t MakeDay(const ISODate& date) {
  auto [year, month, day] = date;
  return FromYearMonthDay(year, month, day);
}

}  
