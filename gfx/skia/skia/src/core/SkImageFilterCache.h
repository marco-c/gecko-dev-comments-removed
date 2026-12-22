






#ifndef SkImageFilterCache_DEFINED
#define SkImageFilterCache_DEFINED

#include "include/core/SkMatrix.h"
#include "include/core/SkRect.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkAssert.h"
#include "include/private/SkDebug.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

class SkImageFilter;
namespace skif { class FilterResult; }

struct SkImageFilterCacheKey {
    SkImageFilterCacheKey(const uint64_t uniqueID, const SkMatrix& matrix,
        const SkIRect& clipBounds, uint32_t srcGenID, const SkIRect& srcSubset)
        : fUniqueID(uniqueID)
        , fMatrix(matrix)
        , fClipBounds(clipBounds)
        , fSrcGenID(srcGenID)
        , fSrcSubset(srcSubset) {
        
        static_assert(sizeof(SkImageFilterCacheKey) == sizeof(uint64_t) + sizeof(SkMatrix) +
                                     sizeof(SkIRect) + sizeof(uint32_t) + 4 * sizeof(int32_t) +
                                     sizeof(uint32_t),
                                     "image_filter_key_tight_packing");
        fMatrix.getType();  
        SkASSERT(fMatrix.isFinite());   
    }

    uint64_t fUniqueID;
    SkMatrix fMatrix;
    SkIRect fClipBounds;
    uint32_t fSrcGenID;
    SkIRect fSrcSubset;
    uint32_t fPad = 0;

    bool operator==(const SkImageFilterCacheKey& other) const {
        return memcmp(this, &other, sizeof(*this)) == 0;
    }
};




class SkImageFilterCache : public SkRefCnt {
public:
    static constexpr size_t kDefaultTransientSize = 32 * 1024 * 1024;

    ~SkImageFilterCache() override {}
    static sk_sp<SkImageFilterCache> Create(size_t maxBytes);

    
    enum class CreateIfNecessary : bool { kNo, kYes };
    static sk_sp<SkImageFilterCache> Get(CreateIfNecessary = CreateIfNecessary::kYes);

    
    
    virtual bool get(const SkImageFilterCacheKey& key,
                     skif::FilterResult* result) const = 0;
    
    
    virtual void set(const SkImageFilterCacheKey& key, const SkImageFilter* filter,
                     const skif::FilterResult& result) = 0;
    virtual void purge() = 0;
    virtual void purgeByImageFilter(const SkImageFilter*) = 0;
    SkDEBUGCODE(virtual int count() const = 0;)
};

#endif
