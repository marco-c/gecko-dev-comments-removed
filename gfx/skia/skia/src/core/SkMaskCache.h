






#ifndef SkMaskCache_DEFINED
#define SkMaskCache_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/core/SkScalar.h"
#include "include/core/SkSpan.h"

class SkCachedData;
class SkRRect;
class SkResourceCache;
enum SkBlurStyle : int;
struct SkMask;
struct SkRect;
template <typename T> class SkTLazy;

class SkMaskCache {
public:
    





    static sk_sp<SkCachedData> Find(SkScalar sigma,
                                    SkBlurStyle style,
                                    const SkRRect& rrect,
                                    SkTLazy<SkMask>* mask,
                                    SkResourceCache* localCache = nullptr);
    static sk_sp<SkCachedData> Find(SkScalar sigma,
                                    SkBlurStyle style,
                                    SkSpan<const SkRect> rects,
                                    SkTLazy<SkMask>* mask,
                                    SkResourceCache* localCache = nullptr);

    


    static void Add(SkScalar sigma,
                    SkBlurStyle style,
                    const SkRRect& rrect,
                    const SkMask& mask,
                    sk_sp<SkCachedData> data,
                    SkResourceCache* localCache = nullptr);
    static void Add(SkScalar sigma,
                    SkBlurStyle style,
                    SkSpan<const SkRect> rects,
                    const SkMask& mask,
                    sk_sp<SkCachedData> data,
                    SkResourceCache* localCache = nullptr);
};

#endif
