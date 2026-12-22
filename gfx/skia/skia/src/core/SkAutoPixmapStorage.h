






#ifndef SkAutoPixmapStorage_DEFINED
#define SkAutoPixmapStorage_DEFINED

#include "include/core/SkPixmap.h"
#include "include/core/SkRefCnt.h"
#include "include/private/SkTemplates.h"

#include <cstddef>

class SkData;
struct SkImageInfo;
struct SkMask;

class [[nodiscard]] SkAutoPixmapStorage : public SkPixmap {
public:
    SkAutoPixmapStorage();
    ~SkAutoPixmapStorage();

    SkAutoPixmapStorage(SkAutoPixmapStorage&& other);

    


    SkAutoPixmapStorage& operator=(SkAutoPixmapStorage&& other);

    






    bool tryAlloc(const SkImageInfo&);

    






    void alloc(const SkImageInfo&);

    



    static size_t AllocSize(const SkImageInfo& info, size_t* rowBytes);

    




    [[nodiscard]] void* detachPixels();

    



    [[nodiscard]] sk_sp<SkData> detachPixelsAsData();

    

    void reset() {
        fStorage.reset();
        this->INHERITED::reset();
    }
    void reset(const SkImageInfo& info, const void* addr, size_t rb) {
        fStorage.reset();
        this->INHERITED::reset(info, addr, rb);
    }

    [[nodiscard]] bool reset(const SkMask& mask) {
        fStorage.reset();
        return this->INHERITED::reset(mask);
    }

private:
    skia_private::UniqueVoidPtr fStorage;

    using INHERITED = SkPixmap;
};

#endif
