






#ifndef SkCapture_DEFINED
#define SkCapture_DEFINED

#include "include/core/SkAlphaType.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkSerialProcs.h"
#include "include/private/SkTArray.h"

#include <optional>

class SkData;
class SkImage;
class SkPicture;

class SkCanvas;
class SkCaptureCanvas;









































class SkCapture : public SkRefCnt {
public:
    struct DrawTask {
        uint32_t fAssetIndex;
    };

    struct RecordingCapture {
        skia_private::TArray<DrawTask> fDrawTasks;
    };

    struct Metadata {
        uint32_t version;
        uint32_t numAssets;
        uint32_t numRecordingCaptures;
    };

    static sk_sp<SkCapture> MakeFromData(sk_sp<const SkData>);
    static sk_sp<SkCapture> MakeEmpty();

    void addAsset(sk_sp<SkPicture>);
    void addRecordingCapture(RecordingCapture);

    sk_sp<SkData> serializeCapture();

    sk_sp<SkPicture> getAsset(int i) const;
    const RecordingCapture* getRecordingCapture(int i) const;
    Metadata getMetadata() const;

private:
    static SkSerialReturnType serializeImageProc(SkImage* img, void* ctx);
    static sk_sp<SkImage> deserializeImageProc(sk_sp<SkData>,
                                               std::optional<SkAlphaType>, void* ctx);

    Metadata fMetadata;
    skia_private::TArray<sk_sp<SkPicture>> fAssets;
    skia_private::TArray<RecordingCapture> fTimeline;

    static const uint32_t kVersion = 0;
};

#endif 
