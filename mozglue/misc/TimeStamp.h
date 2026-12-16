



#ifndef mozilla_TimeStamp_h
#define mozilla_TimeStamp_h

#include "mozilla/Assertions.h"
#include "mozilla/Attributes.h"
#include "mozilla/CheckedArithmetic.h"
#include "mozilla/FloatingPoint.h"
#include "mozilla/Types.h"
#include <algorithm>  
#include <ostream>
#include <stdint.h>
#include <type_traits>

namespace IPC {
template <typename T>
struct ParamTraits;
}  

namespace mozilla {

using TimeStampValue = uint64_t;

class TimeStamp;
class TimeStampTests;




#if defined(_WIN32) || (defined(__APPLE__) && defined(__MACH__))
#  define MOZ_TIMESTAMP_TICK_RATE_IS_DYNAMIC 1
#endif




class BaseTimeDurationPlatformUtils {
 public:
  static MFBT_API double ToSeconds(int64_t aTicks);
  static MFBT_API int64_t TicksFromMilliseconds(double aMilliseconds);
  
  
  static MFBT_API int64_t ToTicksAtRate(int64_t aTicks, uint32_t aRate);
};

namespace detail {











#ifdef MOZ_TIMESTAMP_TICK_RATE_IS_DYNAMIC

MFBT_API int64_t TicksFromSecondCount(int64_t aCount);
MFBT_API int64_t TicksFromMillisecondCount(int64_t aCount);
MFBT_API int64_t TicksFromMicrosecondCount(int64_t aCount);
MFBT_API int64_t TicksFromNanosecondCount(int64_t aCount);







void InitTickScales(uint64_t aTickRateNum, uint64_t aTickRateDen);

#else







constexpr int64_t SaturatingTicks(int64_t aCount, int64_t aTicksPerUnit) {
  int64_t ticks;
  if (MOZ_LIKELY(SafeMul(aCount, aTicksPerUnit, &ticks))) {
    return ticks;
  }
  return aCount < 0 ? INT64_MIN : INT64_MAX;
}
constexpr int64_t TicksFromSecondCount(int64_t aCount) {
  return SaturatingTicks(aCount, 1000000000);
}
constexpr int64_t TicksFromMillisecondCount(int64_t aCount) {
  return SaturatingTicks(aCount, 1000000);
}
constexpr int64_t TicksFromMicrosecondCount(int64_t aCount) {
  return SaturatingTicks(aCount, 1000);
}
constexpr int64_t TicksFromNanosecondCount(int64_t aCount) { return aCount; }

#endif





template <typename T>
inline constexpr bool IsCharacterType =
    std::is_same_v<T, char> || std::is_same_v<T, char8_t> ||
    std::is_same_v<T, char16_t> || std::is_same_v<T, char32_t> ||
    std::is_same_v<T, wchar_t>;

}  







inline int64_t SaturatingTicksFromDouble(double aTicks) {
  
  
  if (aTicks >= double(INT64_MAX)) {
    return INT64_MAX;
  }

  
  if (aTicks <= double(INT64_MIN)) {
    return INT64_MIN;
  }

  return int64_t(aTicks);
}










template <typename ValueCalculator>
class BaseTimeDuration {
 public:
  
  constexpr BaseTimeDuration() : mValue(0) {}
  
  
  struct _SomethingVeryRandomHere;
  MOZ_IMPLICIT BaseTimeDuration(_SomethingVeryRandomHere* aZero) : mValue(0) {
    MOZ_ASSERT(!aZero, "Who's playing funny games here?");
  }
  

  
  template <typename E>
  explicit BaseTimeDuration(const BaseTimeDuration<E>& aOther)
      : mValue(aOther.mValue) {}

  template <typename E>
  BaseTimeDuration& operator=(const BaseTimeDuration<E>& aOther) {
    mValue = aOther.mValue;
    return *this;
  }

  
  
  BaseTimeDuration operator*(const double aMultiplier) const = delete;

  
  
  
  BaseTimeDuration operator/(const double aDivisor) const = delete;

  
  
  double ToSeconds() const {
    if (mValue == INT64_MAX) {
      return PositiveInfinity<double>();
    }
    if (mValue == INT64_MIN) {
      return NegativeInfinity<double>();
    }
    return BaseTimeDurationPlatformUtils::ToSeconds(mValue);
  }
  
  
  double ToMilliseconds() const { return ToSeconds() * 1000.0; }
  
  
  double ToMicroseconds() const { return ToMilliseconds() * 1000.0; }

  
  
  
  
  
  int64_t ToTicksAtRate(uint32_t aRate) const {
    MOZ_ASSERT(aRate > 0, "aRate must be a positive tick rate");
    if (mValue == INT64_MAX) {
      return INT64_MAX;
    }
    if (mValue == INT64_MIN) {
      return INT64_MIN;
    }
    return BaseTimeDurationPlatformUtils::ToTicksAtRate(mValue, aRate);
  }

  
  
  
  
  
  static inline BaseTimeDuration FromSeconds(double aSeconds) {
    return FromMilliseconds(aSeconds * 1000.0);
  }
  static BaseTimeDuration FromMilliseconds(double aMilliseconds) {
    if (aMilliseconds == PositiveInfinity<double>()) {
      return Forever();
    }
    if (aMilliseconds == NegativeInfinity<double>()) {
      return FromTicks(INT64_MIN);
    }
    return FromTicks(
        BaseTimeDurationPlatformUtils::TicksFromMilliseconds(aMilliseconds));
  }
  static inline BaseTimeDuration FromMicroseconds(double aMicroseconds) {
    return FromMilliseconds(aMicroseconds / 1000.0);
  }
  static inline BaseTimeDuration FromNanoseconds(double aNanoseconds) {
    return FromMilliseconds(aNanoseconds / 1000000.0);
  }

  
  
  
  
  
  
  
  
  template <typename T>
    requires(std::is_integral_v<T>)
  static BaseTimeDuration FromSeconds(T aSeconds) {
    return FromIntegerUnits<1>(aSeconds);
  }
  template <typename T>
    requires(std::is_integral_v<T>)
  static BaseTimeDuration FromMilliseconds(T aMilliseconds) {
    return FromIntegerUnits<1000>(aMilliseconds);
  }
  template <typename T>
    requires(std::is_integral_v<T>)
  static BaseTimeDuration FromMicroseconds(T aMicroseconds) {
    return FromIntegerUnits<1000000>(aMicroseconds);
  }
  
  
  
  template <typename T>
    requires(std::is_integral_v<T>)
  static BaseTimeDuration FromNanoseconds(T aNanoseconds) {
    return FromIntegerUnits<1000000000>(aNanoseconds);
  }

  static constexpr BaseTimeDuration Zero() { return BaseTimeDuration(); }
  static constexpr BaseTimeDuration Forever() { return FromTicks(INT64_MAX); }

  BaseTimeDuration operator+(const BaseTimeDuration& aOther) const {
    return FromTicks(ValueCalculator::Add(mValue, aOther.mValue));
  }
  BaseTimeDuration operator-(const BaseTimeDuration& aOther) const {
    return FromTicks(ValueCalculator::Subtract(mValue, aOther.mValue));
  }
  BaseTimeDuration& operator+=(const BaseTimeDuration& aOther) {
    mValue = ValueCalculator::Add(mValue, aOther.mValue);
    return *this;
  }
  BaseTimeDuration& operator-=(const BaseTimeDuration& aOther) {
    mValue = ValueCalculator::Subtract(mValue, aOther.mValue);
    return *this;
  }
  BaseTimeDuration operator-() const {
    
    
    int64_t ticks;
    if (mValue == INT64_MAX) {
      ticks = INT64_MIN;
    } else if (mValue == INT64_MIN) {
      ticks = INT64_MAX;
    } else {
      ticks = -mValue;
    }

    return FromTicks(ticks);
  }

  static BaseTimeDuration Max(const BaseTimeDuration& aA,
                              const BaseTimeDuration& aB) {
    return FromTicks(std::max(aA.mValue, aB.mValue));
  }
  static BaseTimeDuration Min(const BaseTimeDuration& aA,
                              const BaseTimeDuration& aB) {
    return FromTicks(std::min(aA.mValue, aB.mValue));
  }

 public:
  BaseTimeDuration MultDouble(double aMultiplier) const {
    return FromTicks(ValueCalculator::Multiply(mValue, aMultiplier));
  }
  BaseTimeDuration operator*(const int32_t aMultiplier) const {
    return FromTicks(ValueCalculator::Multiply(mValue, aMultiplier));
  }
  BaseTimeDuration operator*(const uint32_t aMultiplier) const {
    return FromTicks(ValueCalculator::Multiply(mValue, aMultiplier));
  }
  BaseTimeDuration operator*(const int64_t aMultiplier) const {
    return FromTicks(ValueCalculator::Multiply(mValue, aMultiplier));
  }
  BaseTimeDuration operator*(const uint64_t aMultiplier) const {
    if (aMultiplier > INT64_MAX) {
      return Forever();
    }
    return FromTicks(ValueCalculator::Multiply(mValue, aMultiplier));
  }
  BaseTimeDuration operator/(const int64_t aDivisor) const {
    MOZ_ASSERT(aDivisor != 0, "Division by zero");
    return FromTicks(ValueCalculator::Divide(mValue, aDivisor));
  }
  double operator/(const BaseTimeDuration& aOther) const {
    MOZ_ASSERT(aOther.mValue != 0, "Division by zero");
    return ValueCalculator::DivideDouble(mValue, aOther.mValue);
  }
  BaseTimeDuration operator%(const BaseTimeDuration& aOther) const {
    MOZ_ASSERT(aOther.mValue != 0, "Division by zero");
    return FromTicks(ValueCalculator::Modulo(mValue, aOther.mValue));
  }

  template <typename E>
  bool operator<(const BaseTimeDuration<E>& aOther) const {
    return mValue < aOther.mValue;
  }
  template <typename E>
  bool operator<=(const BaseTimeDuration<E>& aOther) const {
    return mValue <= aOther.mValue;
  }
  template <typename E>
  bool operator>=(const BaseTimeDuration<E>& aOther) const {
    return mValue >= aOther.mValue;
  }
  template <typename E>
  bool operator>(const BaseTimeDuration<E>& aOther) const {
    return mValue > aOther.mValue;
  }
  template <typename E>
  bool operator==(const BaseTimeDuration<E>& aOther) const {
    return mValue == aOther.mValue;
  }
  template <typename E>
  bool operator!=(const BaseTimeDuration<E>& aOther) const {
    return mValue != aOther.mValue;
  }
  bool IsZero() const { return mValue == 0; }
  explicit operator bool() const { return mValue != 0; }

  friend std::ostream& operator<<(std::ostream& aStream,
                                  const BaseTimeDuration& aDuration) {
    return aStream << aDuration.ToMilliseconds() << " ms";
  }

  
  
  
  
  
  

 private:
  friend class TimeStamp;
  friend struct IPC::ParamTraits<mozilla::BaseTimeDuration<ValueCalculator>>;
  template <typename>
  friend class BaseTimeDuration;

  static constexpr BaseTimeDuration FromTicks(int64_t aTicks) {
    BaseTimeDuration t;
    t.mValue = aTicks;
    return t;
  }

  static BaseTimeDuration FromTicks(double aTicks) {
    return FromTicks(SaturatingTicksFromDouble(aTicks));
  }

  template <uint32_t UnitsPerSecond, typename T>
  static BaseTimeDuration FromIntegerUnits(T aCount) {
    static_assert(!std::is_same_v<T, bool>,
                  "Building a duration out of a bool is almost certainly a "
                  "mistake; pass an integer count of units");
    static_assert(!detail::IsCharacterType<T>,
                  "Building a duration out of a character type is almost "
                  "certainly a mistake; pass an integer count of units");

    int64_t count;
    if constexpr (std::is_unsigned_v<T> && sizeof(T) >= sizeof(int64_t)) {
      
      
      count = aCount > uint64_t(INT64_MAX) ? INT64_MAX : int64_t(aCount);
    } else {
      count = int64_t(aCount);
    }

    if constexpr (UnitsPerSecond == 1) {
      return FromTicks(detail::TicksFromSecondCount(count));
    } else if constexpr (UnitsPerSecond == 1000) {
      return FromTicks(detail::TicksFromMillisecondCount(count));
    } else if constexpr (UnitsPerSecond == 1000000) {
      return FromTicks(detail::TicksFromMicrosecondCount(count));
    } else {
      static_assert(UnitsPerSecond == 1000000000, "No such unit");
      return FromTicks(detail::TicksFromNanosecondCount(count));
    }
  }

  
  int64_t mValue;
};





class TimeDurationValueCalculator {
 public:
  static int64_t Add(int64_t aA, int64_t aB) { return aA + aB; }
  static int64_t Subtract(int64_t aA, int64_t aB) { return aA - aB; }

  template <typename T>
  static int64_t Multiply(int64_t aA, T aB) {
    static_assert(std::is_integral_v<T>,
                  "Using integer multiplication routine with non-integer type."
                  " Further specialization required");
    return aA * static_cast<int64_t>(aB);
  }

  static int64_t Divide(int64_t aA, int64_t aB) { return aA / aB; }
  static double DivideDouble(int64_t aA, int64_t aB) {
    return static_cast<double>(aA) / aB;
  }
  static int64_t Modulo(int64_t aA, int64_t aB) { return aA % aB; }
};

template <>
inline int64_t TimeDurationValueCalculator::Multiply<double>(int64_t aA,
                                                             double aB) {
  return SaturatingTicksFromDouble(static_cast<double>(aA) * aB);
}









typedef BaseTimeDuration<TimeDurationValueCalculator> TimeDuration;
































class TimeStamp {
 public:
  using DurationType = TimeDuration;
  


  constexpr TimeStamp() : mValue(0) {}
  

  








#ifndef _WIN32
  static TimeStamp FromSystemTime(int64_t aSystemTime) {
    static_assert(sizeof(aSystemTime) == sizeof(TimeStampValue),
                  "System timestamp should be same units as TimeStampValue");
    return TimeStamp(aSystemTime);
  }
#endif

  


  constexpr bool IsNull() const { return mValue == 0; }

  



  explicit operator bool() const { return mValue != 0; }

  







  static TimeStamp Now() { return Now(true); }

  











  static TimeStamp NowLoRes() { return Now(false); }

  






  static MFBT_API TimeStamp ProcessCreation();

  








  static MFBT_API TimeStamp FirstTimeStamp();

  




  static MFBT_API void RecordProcessRestart();

#ifdef __linux__
  uint64_t RawClockMonotonicNanosecondsSinceBoot() const {
    return static_cast<uint64_t>(mValue);
  }
#endif

#if defined(__APPLE__) && defined(__MACH__)
  
  MFBT_API uint64_t RawMachAbsoluteTimeNanoseconds() const;
#endif

#ifdef _WIN32
  uint64_t RawQueryPerformanceCounterValue() const {
    return static_cast<uint64_t>(mValue);
  }
#endif

  


  TimeDuration operator-(const TimeStamp& aOther) const {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    MOZ_ASSERT(!aOther.IsNull(), "Cannot compute with aOther null value");
    static_assert(-INT64_MAX > INT64_MIN, "int64_t sanity check");
    int64_t ticks = int64_t(mValue - aOther.mValue);
    
    if (mValue > aOther.mValue) {
      if (ticks < 0) {
        ticks = INT64_MAX;
      }
    } else {
      if (ticks > 0) {
        ticks = INT64_MIN;
      }
    }
    return TimeDuration::FromTicks(ticks);
  }

  TimeStamp operator+(const TimeDuration& aOther) const {
    TimeStamp result = *this;
    result += aOther;
    return result;
  }
  TimeStamp operator-(const TimeDuration& aOther) const {
    TimeStamp result = *this;
    result -= aOther;
    return result;
  }
  TimeStamp& operator+=(const TimeDuration& aOther) {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    TimeStampValue value = mValue + aOther.mValue;
    
    
    
    if (aOther.mValue < 0 && value > mValue) {
      value = 0;
    }
    mValue = value;
    return *this;
  }
  TimeStamp& operator-=(const TimeDuration& aOther) {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    TimeStampValue value = mValue - aOther.mValue;
    
    
    
    if (aOther.mValue > 0 && value > mValue) {
      value = 0;
    }
    mValue = value;
    return *this;
  }

  constexpr bool operator<(const TimeStamp& aOther) const {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    MOZ_ASSERT(!aOther.IsNull(), "Cannot compute with aOther null value");
    return mValue < aOther.mValue;
  }
  constexpr bool operator<=(const TimeStamp& aOther) const {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    MOZ_ASSERT(!aOther.IsNull(), "Cannot compute with aOther null value");
    return mValue <= aOther.mValue;
  }
  constexpr bool operator>=(const TimeStamp& aOther) const {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    MOZ_ASSERT(!aOther.IsNull(), "Cannot compute with aOther null value");
    return mValue >= aOther.mValue;
  }
  constexpr bool operator>(const TimeStamp& aOther) const {
    MOZ_ASSERT(!IsNull(), "Cannot compute with a null value");
    MOZ_ASSERT(!aOther.IsNull(), "Cannot compute with aOther null value");
    return mValue > aOther.mValue;
  }
  bool operator==(const TimeStamp& aOther) const {
    return IsNull() ? aOther.IsNull()
                    : !aOther.IsNull() && mValue == aOther.mValue;
  }
  bool operator!=(const TimeStamp& aOther) const { return !(*this == aOther); }

  
  
  

  static MFBT_API void Startup();
  static MFBT_API void Shutdown();

#if defined(DEBUG)
  TimeStampValue GetValue() const { return mValue; }
#endif

 private:
  friend struct IPC::ParamTraits<mozilla::TimeStamp>;
  friend struct TimeStampInitialization;
  friend class TimeStampTests;

  constexpr MOZ_IMPLICIT TimeStamp(TimeStampValue aValue) : mValue(aValue) {}

  static MFBT_API TimeStamp Now(bool aHighResolution);

  







  static MFBT_API uint64_t ComputeProcessUptime();

  












  TimeStampValue mValue;
};

}  

#endif 
