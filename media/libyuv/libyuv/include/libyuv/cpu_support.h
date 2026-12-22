









#ifndef INCLUDE_LIBYUV_CPU_SUPPORT_H_
#define INCLUDE_LIBYUV_CPU_SUPPORT_H_

#ifdef __cplusplus
namespace libyuv {
extern "C" {
#endif

#if defined(__pnacl__) || defined(__CLR_VER) ||            \
    (defined(__native_client__) && defined(__x86_64__)) || \
    (defined(__i386__) && !defined(__SSE__) && !defined(__clang__))
#define LIBYUV_DISABLE_X86
#endif

#if defined(__native_client__)
#define LIBYUV_DISABLE_NEON
#endif

#if defined(LIBYUV_DISABLE_WASM)
#if !defined(LIBYUV_DISABLE_WASMSIMD)
#define LIBYUV_DISABLE_WASMSIMD
#endif
#if !defined(LIBYUV_DISABLE_RELAXEDSIMD)
#define LIBYUV_DISABLE_RELAXEDSIMD
#endif
#endif


#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
#if !defined(LIBYUV_MSAN)
#define LIBYUV_MSAN 1
#endif
#if !defined(LIBYUV_DISABLE_NEON)
#define LIBYUV_DISABLE_NEON
#endif
#if !defined(LIBYUV_DISABLE_SME)
#define LIBYUV_DISABLE_SME
#endif
#if !defined(LIBYUV_DISABLE_SVE)
#define LIBYUV_DISABLE_SVE
#endif
#if !defined(LIBYUV_DISABLE_RVV)
#define LIBYUV_DISABLE_RVV
#endif
#if !defined(LIBYUV_DISABLE_LSX)
#define LIBYUV_DISABLE_LSX
#endif
#if !defined(LIBYUV_DISABLE_LASX)
#define LIBYUV_DISABLE_LASX
#endif
#if !defined(LIBYUV_ENABLE_ROWWIN)
#define LIBYUV_ENABLE_ROWWIN
#endif
#endif  
#endif  



#if defined(LIBYUV_DISABLE_ASM)
#if !defined(LIBYUV_DISABLE_X86)
#define LIBYUV_DISABLE_X86
#endif
#if !defined(LIBYUV_DISABLE_NEON)
#define LIBYUV_DISABLE_NEON
#endif
#if !defined(LIBYUV_DISABLE_SVE)
#define LIBYUV_DISABLE_SVE
#endif
#if !defined(LIBYUV_DISABLE_SME)
#define LIBYUV_DISABLE_SME
#endif
#if !defined(LIBYUV_DISABLE_RVV)
#define LIBYUV_DISABLE_RVV
#endif
#if !defined(LIBYUV_DISABLE_LSX)
#define LIBYUV_DISABLE_LSX
#endif
#if !defined(LIBYUV_DISABLE_LASX)
#define LIBYUV_DISABLE_LASX
#endif
#endif  


#if defined(__clang__) && defined(__aarch64__) && !defined(LIBYUV_DISABLE_NEON)
#if (__clang_major__ < 3) || (__clang_major__ == 3 && (__clang_minor__ < 5))
#define LIBYUV_DISABLE_NEON
#endif  
#endif  


#if defined(__GNUC__) && !defined(__clang__) && \
    !defined(LIBYUV_ENABLE_ROWWIN) &&           \
    (defined(__x86_64__) || defined(__i386__))
#if (__GNUC__ > 4) || (__GNUC__ == 4 && (__GNUC_MINOR__ >= 7))
#define GCC_HAS_AVX2 1
#endif  
#endif  


#if defined(__GNUC__) && !defined(__clang__) && \
    !defined(LIBYUV_ENABLE_ROWWIN) && defined(__x86_64__)
#if (__GNUC__ >= 9)
#define GCC_HAS_AVX512 1
#endif  
#if (__GNUC__ >= 11)
#define GCC_HAS_ACEV1 1
#endif  
#endif  



#if defined(GCC_HAS_AVX512)
#define LIBYUV_TARGET_AVX512BW \
  __attribute__((target("avx512bw,avx512vl,avx512f,bmi2")))
#define LIBYUV_TARGET_AVX512VBMI \
  __attribute__((target("avx512vbmi,avx512bw,avx512vl,avx512f,bmi2")))
#define LIBYUV_TARGET_AVX512VNNI \
  __attribute__((target("avx512vnni,avx512bw,avx512vl,avx512f,bmi2")))
#define LIBYUV_TARGET_AVX512VNNIVBMI \
  __attribute__((                    \
      target("avx512vnni,avx512vbmi,avx512bw,avx512vl,avx512f,bmi2")))
#elif !defined(LIBYUV_ENABLE_ROWWIN) && \
    !(defined(_MSC_VER) && !defined(__clang__))
#define LIBYUV_TARGET_AVX512BW
#define LIBYUV_TARGET_AVX512VBMI
#define LIBYUV_TARGET_AVX512VNNI
#define LIBYUV_TARGET_AVX512VNNIVBMI
#endif

#if defined(GCC_HAS_ACEV1)
#define LIBYUV_TARGET_ACEV1 \
  __attribute__((target("amx-tile,avx512bw,avx512vl,avx512f,bmi2")))
#elif !defined(LIBYUV_ENABLE_ROWWIN) && \
    !(defined(_MSC_VER) && !defined(__clang__))
#define LIBYUV_TARGET_ACEV1
#endif


#if defined(__clang__) && !defined(LIBYUV_ENABLE_ROWWIN) && \
    (defined(__x86_64__) || defined(__i386__))
#if (__clang_major__ > 3) || (__clang_major__ == 3 && (__clang_minor__ >= 4))
#define CLANG_HAS_AVX2 1
#endif  
#endif  


#if defined(__clang__) && !defined(LIBYUV_ENABLE_ROWWIN) && defined(__x86_64__)


#if (__clang_major__ >= 7) && !defined(__APPLE__)
#define CLANG_HAS_AVX512 1
#endif  
#endif  


#if defined(__clang__) && !defined(LIBYUV_ENABLE_ROWWIN) && defined(__x86_64__)
#if (__clang_major__ >= 11) && !defined(__APPLE__)
#define CLANG_HAS_ACEV1 1
#endif  
#endif  


#if ((defined(_M_IX86) || defined(_M_X64)) && !defined(__clang__) && \
     defined(_MSC_VER) && _MSC_VER >= 1700) ||                       \
    (defined(LIBYUV_ENABLE_ROWWIN) && defined(__clang__) &&          \
     (defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || \
      defined(_M_IX86)) &&                                           \
     ((__clang_major__ > 3) ||                                       \
      (__clang_major__ == 3 && (__clang_minor__ >= 4))))
#define VISUALC_HAS_AVX2 1
#endif  


#if (defined(_M_X64) || defined(__x86_64__)) &&                        \
    ((!defined(__clang__) && defined(_MSC_VER) && _MSC_VER >= 1920) || \
     (defined(LIBYUV_ENABLE_ROWWIN) && defined(__clang__) &&           \
      (__clang_major__ >= 7) && !defined(__APPLE__)))
#define VISUALC_HAS_AVX512 1
#endif  

#if defined(LIBYUV_ENABLE_SME) && !defined(LIBYUV_DISABLE_ASM)
#undef LIBYUV_DISABLE_SME
#endif


#if defined(__aarch64__) && !defined(LIBYUV_DISABLE_SVE)
#if (defined(__clang__) && (__clang_major__ < 11)) || \
    (!defined(__clang__) && defined(__GNUC__) && (__GNUC__ < 10))
#define LIBYUV_DISABLE_SVE
#endif
#endif



#if !defined(LIBYUV_DISABLE_SME) && defined(__aarch64__)
#if defined(__clang__) && ((defined(__linux__) && (__clang_major__ >= 18)) || \
                           (defined(__APPLE__) && (__clang_major__ >= 17)))
#define CLANG_HAS_SME 1
#elif defined(__linux__) && !defined(__clang__) && defined(__GNUC__) && \
    (__GNUC__ >= 15)
#define GCC_HAS_SME 1
#endif
#endif

#ifdef __cplusplus
}  
}  
#endif

#endif  
