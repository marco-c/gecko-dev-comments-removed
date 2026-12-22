





#include "src/core/SkCachedData.h"

#include "include/private/SkMalloc.h"
#include "include/private/SkOnlyStackAllocatable.h"
#include "include/private/chromium/SkDiscardableMemory.h"

SkCachedData::SkCachedData(void* data, size_t size)
        : fStorage(std::in_place_type<MallocStorage>, data), fData(data), fSize(size) {}

SkCachedData::SkCachedData(size_t size, SkDiscardableMemory* dm)
        : fStorage(std::in_place_type<DiscardableStorage>, dm)
        , fData(dm ? dm->data() : nullptr)
        , fSize(size) {}

SkCachedData::~SkCachedData() = default;

SkDiscardableMemory* SkCachedData::diagnostic_only_getDiscardable() const {
    if (auto* dm = std::get_if<DiscardableStorage>(&fStorage)) {
        return dm->get();
    }
    return nullptr;
}

class SkCachedData::AutoMutexWritable {
public:
    SK_ONLY_STACK_ALLOCATABLE;

    AutoMutexWritable(const SkCachedData* cd) : fCD(const_cast<SkCachedData*>(cd)) {
        fCD->fMutex.acquire();
        fCD->validate();
    }
    ~AutoMutexWritable() {
        fCD->validate();
        fCD->fMutex.release();
    }

    SkCachedData* get() { return fCD; }
    SkCachedData* operator->() { return fCD; }

private:
    SkCachedData* fCD;
};

void SkCachedData::internalRef(bool fromCache) const {
    AutoMutexWritable(this)->inMutexRef(fromCache);
}

void SkCachedData::internalUnref(bool fromCache) const {
    bool shouldDelete = false;
    {
        AutoMutexWritable amw(this);
        shouldDelete = amw->inMutexUnref(fromCache);
    }
    if (shouldDelete) {
        
        delete this;
    }
}



void SkCachedData::inMutexRef(bool fromCache) {
    if ((1 == fRefCnt) && fInCache) {
        this->inMutexLock();
    }

    fRefCnt += 1;
    if (fromCache) {
        SkASSERT(!fInCache);
        fInCache = true;
    }
}

bool SkCachedData::inMutexUnref(bool fromCache) {
    switch (--fRefCnt) {
        case 0:
            
            if (fIsLocked) {
                this->inMutexUnlock();
            }
            break;
        case 1:
            if (fInCache && !fromCache) {
                
                
                
                this->inMutexUnlock();
            }
            break;
        default:
            break;
    }

    if (fromCache) {
        SkASSERT(fInCache);
        fInCache = false;
    }

    
    return 0 == fRefCnt;
}

void SkCachedData::inMutexLock() {
    fMutex.assertHeld();

    SkASSERT(!fIsLocked);
    fIsLocked = true;

    if (auto* dm = std::get_if<DiscardableStorage>(&fStorage)) {
        if ((*dm)->lock()) {
            void* ptr = (*dm)->data();
            SkASSERT(ptr);
            this->setData(ptr);
        } else {
            this->setData(nullptr);  
        }
    } else if (auto* m = std::get_if<MallocStorage>(&fStorage)) {
        this->setData(m->get());
    }
}

void SkCachedData::inMutexUnlock() {
    fMutex.assertHeld();

    SkASSERT(fIsLocked);
    fIsLocked = false;

    const bool hadData = fData != nullptr;
    this->setData(nullptr);  
    if (auto* dm = std::get_if<DiscardableStorage>(&fStorage)) {
        if (hadData) {  
            (*dm)->unlock();
        }
    }
    
}



#ifdef SK_DEBUG
void SkCachedData::validate() const {
    if (fIsLocked) {
        SkASSERT((fInCache && fRefCnt > 1) || !fInCache);
        if (auto* m = std::get_if<MallocStorage>(&fStorage)) {
            SkASSERT(fData == m->get());
        }
        
        
    } else {
        SkASSERT((fInCache && 1 == fRefCnt) || (0 == fRefCnt));
        SkASSERT(nullptr == fData);
    }
}
#endif
