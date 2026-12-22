






#ifndef SkPicture_DEFINED
#define SkPicture_DEFINED

#include "include/core/SkRect.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkShader.h"  
#include "include/core/SkTypes.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>

class SkBBoxHierarchy;
class SkCanvas;
class SkData;
class SkMatrix;
class SkRecord;
class SkSnapshotArray;
class SkStream;
class SkWStream;
enum class SkFilterMode;
struct SkDeserialProcs;
struct SkSerialProcs;


#include "include/core/SkTileMode.h"  













class SK_API SkPicture : public SkRefCnt {
public:
    ~SkPicture() override;

    












    static sk_sp<SkPicture> MakeFromStream(SkStream* stream,
                                           const SkDeserialProcs* procs = nullptr);

    












    static sk_sp<SkPicture> MakeFromData(const SkData* data,
                                         const SkDeserialProcs* procs = nullptr);

    






    static sk_sp<SkPicture> MakeFromData(const void* data,
                                         size_t size,
                                         const SkDeserialProcs* procs = nullptr);

    






    class SK_API AbortCallback {
    public:
        

        virtual ~AbortCallback() = default;

        













        virtual bool abort() = 0;

    protected:
        AbortCallback() = default;
        AbortCallback(const AbortCallback&) = delete;
        AbortCallback& operator=(const AbortCallback&) = delete;
    };

    










    void playback(SkCanvas* canvas, AbortCallback* callback = nullptr) const;

    










    SkRect cullRect() const { return fCullRect; }

    



    uint32_t uniqueID() const { return fUniqueID; }

    
















    sk_sp<SkData> serialize(const SkSerialProcs* procs = nullptr) const;

    















    void serialize(SkWStream* stream, const SkSerialProcs* procs = nullptr) const;

    











    static sk_sp<SkPicture> MakePlaceholder(SkRect cull);

    











    int approximateOpCount(bool nested = false) const;

    






    size_t approximateBytesUsed() const;

    












    sk_sp<SkShader> makeShader(SkTileMode tmx,
                               SkTileMode tmy,
                               SkFilterMode mode,
                               const SkMatrix* localMatrix,
                               const SkRect* tileRect) const;

    sk_sp<SkShader> makeShader(SkTileMode tmx, SkTileMode tmy, SkFilterMode mode) const {
        return this->makeShader(tmx, tmy, mode, nullptr, nullptr);
    }

private:
    SkPicture(const SkRect& cull,
              sk_sp<const SkRecord> record,
              std::unique_ptr<const SkSnapshotArray> drawablePicts,
              sk_sp<const SkBBoxHierarchy> bbh,
              size_t approxBytesUsedBySubPictures);

    friend class SkPicturePriv;

    void serialize(SkWStream*, const SkSerialProcs*, class SkRefCntSet* typefaces,
        bool textBlobsOnly=false) const;
    static sk_sp<SkPicture> MakeFromStreamPriv(SkStream*, const SkDeserialProcs*,
                                               class SkTypefacePlayback*,
                                               int recursionLimit);
    friend class SkPictureData;

    







    static bool StreamIsSKP(SkStream*, struct SkPictInfo*);
    static bool BufferIsSKP(class SkReadBuffer*, struct SkPictInfo*);
    friend bool SkPicture_StreamIsSKP(SkStream*, struct SkPictInfo*);

    static bool IsValidPictInfo(const struct SkPictInfo& info);
    static sk_sp<SkPicture> Forwardport(const struct SkPictInfo&,
                                        const class SkPictureData*,
                                        class SkReadBuffer* buffer);

    struct SkPictInfo createHeader() const;
    class SkPictureData* backport() const;

    
    
    bool isPlaceholder() const { return !fRecord; }

    const uint32_t fUniqueID;
    const SkRect fCullRect;
    const size_t fApproxBytesUsedBySubPictures;
    const sk_sp<const SkRecord> fRecord;
    const std::unique_ptr<const SkSnapshotArray> fDrawablePicts;
    const sk_sp<const SkBBoxHierarchy> fBBH;

    mutable std::atomic<bool> fAddedToCache{false};
};

#endif
