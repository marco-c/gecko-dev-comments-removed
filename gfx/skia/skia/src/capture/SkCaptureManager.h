






#ifndef SkCaptureManager_DEFINED
#define SkCaptureManager_DEFINED

#include "include/core/SkPicture.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkSpan.h"
#include "include/private/SkTArray.h"

#include <atomic>
#include <cstdint>
#include <map>

class SkCanvas;
class SkCapture;
class SkCaptureAsset;
class SkCaptureCanvas;
class SkSurface;





class SkCaptureManager : public SkRefCnt {
public:
    SkCaptureManager();

    SkCanvas* makeCaptureCanvas(SkCanvas* canvas);

    
    
    void deregisterCaptureCanvas(SkCanvas* canvas);

    
    
    
    
    
    sk_sp<SkCaptureAsset> snapPicture(SkSurface*);

    void toggleCapture(bool capturing);

    bool isCurrentlyCapturing() const {
        return fIsCurrentlyCapturing;
    }

    






    skia_private::TArray<sk_sp<SkCaptureAsset>> snapDrawTasksForStorageIDs(
            SkSpan<const uint32_t> storageIds);
    void onInsertRecording(const skia_private::TArray<sk_sp<SkCaptureAsset>>& capturedPictures);

    sk_sp<SkCapture> getLastCapture() const;

private:
    
    
    
    
    void captureUninsertedDrawTasks();
    sk_sp<SkCaptureAsset> snapAndIncrement(SkCaptureCanvas*);

    std::atomic<bool> fIsCurrentlyCapturing = false;
    skia_private::TArray<std::unique_ptr<SkCaptureCanvas>> fTrackedCanvases;
    sk_sp<SkCapture> fActiveCapture;

    sk_sp<SkCapture> fLastCapture;
};

#endif  
