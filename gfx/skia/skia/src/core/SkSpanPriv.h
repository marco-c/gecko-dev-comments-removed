






#ifndef SkSpanPriv_DEFINED
#define SkSpanPriv_DEFINED

#include "include/core/SkSpan.h"
#include "include/private/SkMalloc.h"

#include <algorithm>

class SkSpanPriv {
public:
    template <typename T, size_t ExtentA, size_t ExtentB>
    static bool EQ(SkSpan<T, ExtentA> a, SkSpan<T, ExtentB> b) {
        if (a.size() != b.size()) {
            return false;
        }
        if (a.empty()) {
            return true;
        }
        return (a.data() == b.data()) || std::equal(a.begin(), a.end(), b.begin());
    }

    template <typename T, size_t Extent>
    static void Copy(SkSpan<T, Extent> dst, std::type_identity_t<SkSpan<const T>> src) {
        SkASSERT_RELEASE(dst.size() == src.size());
        sk_careful_memcpy(dst.data(), src.data(), src.size_bytes());
    }
};

#endif
