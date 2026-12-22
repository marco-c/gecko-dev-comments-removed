





















#ifndef mozilla_Utf8Iter_h
#define mozilla_Utf8Iter_h

#include "mozilla/Assertions.h"
#include "mozilla/Attributes.h"
#include "mozilla/Maybe.h"
#include "mozilla/TextUtils.h"
#include "mozilla/Utf8.h"

#include <cstddef>
#include <cstdint>

namespace mozilla {

namespace detail {

class alignas(64) Utf8Data {  
 public:
  
  
  
  
  
  
  
  constexpr Utf8Data() : mTable{} {
    
    for (unsigned i = 0; i < 0x100; ++i) {
      
      
      uint8_t second = uint8_t(i);
      uint8_t combined = 1 << 2;  
      if (second < 0x80 || second > 0xBF) {
        combined |= 1 << 3;  
      }
      if (second < 0xA0 || second > 0xBF) {
        combined |= 1 << 4;  
      }
      if (second < 0x80 || second > 0x9F) {
        combined |= 1 << 5;  
      }
      if (second < 0x90 || second > 0xBF) {
        combined |= 1 << 6;  
      }
      if (second < 0x80 || second > 0x8F) {
        combined |= 1 << 7;  
      }
      mTable[second] = combined;
    }

    
    for (unsigned i = 0x80; i < 0x100; ++i) {
      uint8_t first = uint8_t(i);
      uint8_t lane = 0;
      if ((first >= 0xC2 && first <= 0xDF) ||
          (first >= 0xE1 && first <= 0xEC) ||
          (first >= 0xEE && first <= 0xEF) ||
          (first >= 0xF1 && first <= 0xF3)) {
        lane = 1 << 3;  
      } else if (first == 0xE0) {
        lane = 1 << 4;  
      } else if (first == 0xED) {
        lane = 1 << 5;  
      } else if (first == 0xF0) {
        lane = 1 << 6;  
      } else if (first == 0xF4) {
        lane = 1 << 7;  
      } else {
        lane = 1 << 2;  
      }
      mTable[0x80 + first] = lane;
    }
  }

  
  
  
  constexpr uint8_t lookup(uint8_t first, uint8_t second) const {
    return mTable[second] & mTable[size_t(first) + 0x80];
  }

  
  
  
  
  constexpr bool AsciiLeadsMarkedInvalid() const {
    for (unsigned i = 0; i < 0x80; ++i) {
      if ((mTable[0x80 + i] & (1 << 2)) == 0) {
        return false;
      }
    }
    return true;
  }

 private:
  uint8_t mTable[384];
};


inline constexpr Utf8Data kUtf8Data;

static_assert(kUtf8Data.AsciiLeadsMarkedInvalid(),
              "ASCII lead entries must have the invalid-lead lane set");


class PreparedTwoBytes {
 public:
  constexpr PreparedTwoBytes(uint8_t first, uint8_t second)
      : mFirst(first),
        mSecond(second),
        mCheck(kUtf8Data.lookup(first, second)) {}

  
  
  constexpr bool SequencePrefix() const { return mCheck == 0; }

  constexpr uint8_t First() const { return mFirst; }
  constexpr uint8_t Second() const { return mSecond; }

 private:
  friend class PreparedThreeBytes;
  uint8_t mFirst;
  uint8_t mSecond;
  
  
  uint8_t mCheck;
};


class PreparedThreeBytes {
 public:
  constexpr PreparedThreeBytes(uint8_t first, uint8_t second, uint8_t third)
      : PreparedThreeBytes(PreparedTwoBytes(first, second), third) {}

  constexpr PreparedThreeBytes(PreparedTwoBytes prepared, uint8_t third)
      : mFirst(prepared.mFirst),
        mSecond(prepared.mSecond),
        mThird(third),
        mCheck(uint8_t(prepared.mCheck | (third >> 6))) {}

  
  
  constexpr bool PrefixOfFourByte() const {
    return ((uint16_t(mCheck) << 8) | uint16_t(mFirst & 0b1111'1000)) ==
           0b10'1111'0000;
  }

  
  
  
  
  constexpr bool ThreeByteSequence() const {
    
    
    
    
    
    
    
    
    
    
    return ((uint16_t(mFirst & 0b1111'0000) << 4) | uint16_t(mCheck)) ==
           0b1110'0000'0010;
  }

  
  
  
  
  constexpr bool FourByteSequence(uint8_t aFourth) const {
    
    
    
    
    
    
    
    
    
    
    
    
    return ((uint16_t(mCheck) << 8) |
            uint16_t((mFirst & 0b1111'1000) | (aFourth >> 6))) ==
           0b10'1111'0010;
  }

  constexpr uint8_t First() const { return mFirst; }
  constexpr uint8_t Second() const { return mSecond; }
  constexpr uint8_t Third() const { return mThird; }

 private:
  uint8_t mFirst;
  uint8_t mSecond;
  uint8_t mThird;
  
  
  
  uint8_t mCheck;
};

inline constexpr char16_t kReplacementCharacter = 0xFFFD;


constexpr bool IsTwoByteSequence(uint8_t aFirst, uint8_t aSecond) {
  return aFirst >= 0xC2 && aFirst <= 0xDF && aSecond >= 0x80 && aSecond <= 0xBF;
}




constexpr char16_t DecodeTwoByteSequence(uint8_t aFirst, uint8_t aSecond) {
  return char16_t((uint32_t(aFirst & 0b1'1111) << 6) |
                  uint32_t(aSecond & 0b11'1111));
}




constexpr char16_t DecodeThreeByteSequence(uint8_t aFirst, uint8_t aSecond,
                                           uint8_t aThird) {
  return char16_t((uint32_t(aFirst & 0b1111) << 12) |
                  (uint32_t(aSecond & 0b11'1111) << 6) |
                  uint32_t(aThird & 0b11'1111));
}




constexpr char32_t DecodeFourByteSequence(uint8_t aFirst, uint8_t aSecond,
                                          uint8_t aThird, uint8_t aFourth) {
  return char32_t(
      (uint32_t(aFirst & 0b111) << 18) | (uint32_t(aSecond & 0b11'1111) << 12) |
      (uint32_t(aThird & 0b11'1111) << 6) | uint32_t(aFourth & 0b11'1111));
}













template <typename Iter, typename EndIter>
MOZ_COLD MOZ_NEVER_INLINE constexpr char16_t LossyDecodeOneUtf8BmpFallback(
    const uint8_t aFirst, Iter* aIter, const EndIter aEnd) {
  MOZ_ASSERT(!IsAscii(aFirst));
  const size_t remaining = size_t(aEnd - *aIter);
  if (remaining >= 1) {
    const uint8_t second = Utf8Unit((*aIter)[0]).toUint8();
    if (IsTwoByteSequence(aFirst, second)) {
      *aIter += 1;
      return DecodeTwoByteSequence(aFirst, second);
    }
    const PreparedTwoBytes preparedTwo(aFirst, second);
    if (remaining >= 2) {
      const uint8_t third = Utf8Unit((*aIter)[1]).toUint8();
      const PreparedThreeBytes preparedThree(preparedTwo, third);
      if (preparedThree.ThreeByteSequence()) {
        *aIter += 2;
        return DecodeThreeByteSequence(aFirst, second, third);
      }
      
      
      
      
      
      
      if (preparedThree.PrefixOfFourByte()) {
        *aIter += 2;
        return kReplacementCharacter;
      }
    }
    
    
    
    
    if (preparedTwo.SequencePrefix()) {
      *aIter += 1;
      return kReplacementCharacter;
    }
  }
  return kReplacementCharacter;
}



template <typename Iter, typename EndIter>
MOZ_COLD MOZ_NEVER_INLINE Maybe<char16_t> DecodeOneUtf8BmpFallback(
    const uint8_t aFirst, Iter* aIter, const EndIter aEnd) {
  MOZ_ASSERT(!IsAscii(aFirst));
  const size_t remaining = size_t(aEnd - *aIter);
  if (remaining >= 1) {
    const uint8_t second = Utf8Unit((*aIter)[0]).toUint8();
    if (IsTwoByteSequence(aFirst, second)) {
      *aIter += 1;
      return Some(DecodeTwoByteSequence(aFirst, second));
    }
    const PreparedTwoBytes preparedTwo(aFirst, second);
    if (remaining >= 2) {
      const uint8_t third = Utf8Unit((*aIter)[1]).toUint8();
      const PreparedThreeBytes preparedThree(preparedTwo, third);
      if (preparedThree.ThreeByteSequence()) {
        *aIter += 2;
        return Some(DecodeThreeByteSequence(aFirst, second, third));
      }
      
      
      
      
      
      
      if (preparedThree.PrefixOfFourByte()) {
        *aIter += 2;
        return Nothing();
      }
    }
    
    
    
    
    if (preparedTwo.SequencePrefix()) {
      *aIter += 1;
      return Nothing();
    }
  }
  return Nothing();
}

}  
















template <typename Iter, typename EndIter>
constexpr MOZ_ALWAYS_INLINE char32_t LossyDecodeOneUtf8Scalar(
    const Utf8Unit aNonAsciiLeadUnit, Iter* aIter, const EndIter& aEnd) {
  
  const uint8_t first = aNonAsciiLeadUnit.toUint8();
  MOZ_ASSERT(!IsAscii(first));
  MOZ_ASSERT(aEnd - *aIter >= 0);
  if (aEnd - *aIter >= 3) {
    const uint8_t second = Utf8Unit((*aIter)[0]).toUint8();
    if (detail::IsTwoByteSequence(first, second)) {
      *aIter += 1;
      return detail::DecodeTwoByteSequence(first, second);
    }
    const uint8_t third = Utf8Unit((*aIter)[1]).toUint8();
    const detail::PreparedThreeBytes preparedThree(first, second, third);
    if (preparedThree.ThreeByteSequence()) {
      *aIter += 2;
      return detail::DecodeThreeByteSequence(first, second, third);
    }
    const uint8_t fourth = Utf8Unit((*aIter)[2]).toUint8();
    if (preparedThree.FourByteSequence(fourth)) {
      *aIter += 3;
      return detail::DecodeFourByteSequence(first, second, third, fourth);
    }
  }
  
  
  Iter iter = *aIter;
  const char16_t bmp =
      detail::LossyDecodeOneUtf8BmpFallback(first, &iter, aEnd);
  *aIter = iter;
  return bmp;
}






















template <typename Iter, typename EndIter>
MOZ_ALWAYS_INLINE Maybe<char32_t> DecodeOneUtf8Scalar(
    const Utf8Unit aNonAsciiLeadUnit, Iter* aIter, const EndIter& aEnd) {
  const uint8_t first = aNonAsciiLeadUnit.toUint8();
  MOZ_ASSERT(!IsAscii(first));
  MOZ_ASSERT(aEnd - *aIter >= 0);
  if (aEnd - *aIter >= 3) {
    const uint8_t second = Utf8Unit((*aIter)[0]).toUint8();
    if (detail::IsTwoByteSequence(first, second)) {
      *aIter += 1;
      return Some(char32_t(detail::DecodeTwoByteSequence(first, second)));
    }
    const uint8_t third = Utf8Unit((*aIter)[1]).toUint8();
    const detail::PreparedThreeBytes preparedThree(first, second, third);
    if (preparedThree.ThreeByteSequence()) {
      *aIter += 2;
      return Some(
          char32_t(detail::DecodeThreeByteSequence(first, second, third)));
    }
    const uint8_t fourth = Utf8Unit((*aIter)[2]).toUint8();
    if (preparedThree.FourByteSequence(fourth)) {
      *aIter += 3;
      return Some(detail::DecodeFourByteSequence(first, second, third, fourth));
    }
  }
  
  
  Iter iter = *aIter;
  const Maybe<char16_t> bmp =
      detail::DecodeOneUtf8BmpFallback(first, &iter, aEnd);
  *aIter = iter;
  if (bmp.isNothing()) {
    return Nothing();
  }
  return Some(char32_t(*bmp));
}









template <typename Iter, typename EndIter>
MOZ_ALWAYS_INLINE Maybe<char16_t> DecodeOneUtf8ScalarToUtf16(
    const Utf8Unit aNonAsciiLeadUnit, Iter* aIter, const EndIter& aEnd,
    char16_t* aLowSurrogate) {
  const uint8_t first = aNonAsciiLeadUnit.toUint8();
  MOZ_ASSERT(!IsAscii(first));
  MOZ_ASSERT(aEnd - *aIter >= 0);
  *aLowSurrogate = 0;
  if (aEnd - *aIter >= 3) {
    const uint8_t second = Utf8Unit((*aIter)[0]).toUint8();
    if (detail::IsTwoByteSequence(first, second)) {
      *aIter += 1;
      return Some(detail::DecodeTwoByteSequence(first, second));
    }
    const uint8_t third = Utf8Unit((*aIter)[1]).toUint8();
    const detail::PreparedThreeBytes preparedThree(first, second, third);
    if (preparedThree.ThreeByteSequence()) {
      *aIter += 2;
      return Some(detail::DecodeThreeByteSequence(first, second, third));
    }
    const uint8_t fourth = Utf8Unit((*aIter)[2]).toUint8();
    if (preparedThree.FourByteSequence(fourth)) {
      *aIter += 3;
      const char32_t scalar =
          detail::DecodeFourByteSequence(first, second, third, fourth);
      *aLowSurrogate = char16_t(0xDC00 + (scalar & 0x3FF));
      return Some(char16_t(0xD7C0 + (scalar >> 10)));
    }
  }
  
  
  Iter iter = *aIter;
  const Maybe<char16_t> bmp =
      detail::DecodeOneUtf8BmpFallback(first, &iter, aEnd);
  *aIter = iter;
  return bmp;
}

namespace detail {












template <typename Iter, typename EndIter, typename Hasher>
constexpr MOZ_ALWAYS_INLINE void LossyAddOneUtf8ScalarToUTF16Hasher(
    const Utf8Unit aNonAsciiLeadUnit, Iter* aIter, const EndIter& aEnd,
    Hasher& aHasher) {
  
  
  const uint8_t first = aNonAsciiLeadUnit.toUint8();
  MOZ_ASSERT(!IsAscii(first));
  MOZ_ASSERT(aEnd - *aIter >= 0);
  if (aEnd - *aIter >= 3) {
    const uint8_t second = Utf8Unit((*aIter)[0]).toUint8();
    if (IsTwoByteSequence(first, second)) {
      *aIter += 1;
      aHasher.Add(DecodeTwoByteSequence(first, second));
      return;
    }
    const uint8_t third = Utf8Unit((*aIter)[1]).toUint8();
    const PreparedThreeBytes preparedThree(first, second, third);
    if (preparedThree.ThreeByteSequence()) {
      *aIter += 2;
      aHasher.Add(DecodeThreeByteSequence(first, second, third));
      return;
    }
    const uint8_t fourth = Utf8Unit((*aIter)[2]).toUint8();
    if (preparedThree.FourByteSequence(fourth)) {
      *aIter += 3;
      const char32_t scalar =
          DecodeFourByteSequence(first, second, third, fourth);
      aHasher.Add(char16_t(0xD7C0 + (scalar >> 10)));
      aHasher.Add(char16_t(0xDC00 + (scalar & 0x3FF)));
      return;
    }
  }
  
  
  Iter iter = *aIter;
  aHasher.Add(LossyDecodeOneUtf8BmpFallback(first, &iter, aEnd));
  *aIter = iter;
}

}  

}  

#endif  
