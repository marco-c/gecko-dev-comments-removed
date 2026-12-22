






#ifndef SkPixelStorage_DEFINED
#define SkPixelStorage_DEFINED

#include <cstdint>
#include <atomic>
#include "include/core/SkRefCnt.h"






class SkPixelStorage : public SkRefCnt {
public:
    enum Type {
        kTextureProxy,
        kPixelRef,
    };

    struct Key {
        uint32_t fStorageID = 0;
        uint32_t fContentID = 0;

        bool isValid() const { return fStorageID != 0; }
        bool operator==(const Key& o) const {
            return fStorageID == o.fStorageID && fContentID == o.fContentID;
        }
        bool operator!=(const Key& o) const { return !(*this == o); }
    };

    struct Provenance {
        enum class Source : uint8_t {
            kUnknown = 0,
            kClientRequest = 1, 
            kCopy = 2, 
        };

        Source fSource = Source::kUnknown;

        
        Key fParentKey;

        static Provenance ClientRequest() {
            return {Source::kClientRequest, {}};
        }

        static Provenance Copy(Key parentKey) {
            return {Source::kCopy, parentKey};
        }

        static Provenance Copy(uint32_t parentStorageID, uint32_t parentContentID) {
            return {Source::kCopy, {parentStorageID, parentContentID}};
        }

        bool isClientRequest() const { return fSource == Source::kClientRequest; }
        bool isCopy() const { return fSource == Source::kCopy; }
        bool hasParent() const { return isCopy() && fParentKey.isValid(); }
    };

    SkPixelStorage(Type type);
    ~SkPixelStorage() override = default;

    uint32_t getPixelStorageId() const { return fID; }
    Type type() const { return fType; }

    uint32_t getContentId() const { return fContentID.load(std::memory_order_relaxed); }
    uint32_t incrementContentId() { return fContentID.fetch_add(1, std::memory_order_relaxed) + 1; }

    void setProvenance(Provenance provenance) { fProvenance = provenance; }
    Provenance provenance() const { return fProvenance; }

private:
    Type fType;
    



    uint32_t fID;
    



    std::atomic<uint32_t> fContentID = 0;

    Provenance fProvenance;

    static uint32_t NextId();
};

#endif
