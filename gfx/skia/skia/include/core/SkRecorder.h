





#ifndef SkRecorder_DEFINED
#define SkRecorder_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"
#include "include/private/SkTArray.h"

class SkCanvas;
class SkCaptureAsset;
class SkSurface;

namespace skcpu {
class Recorder;
}

class SK_API SkRecorder {
public:
    SkRecorder();
    virtual ~SkRecorder();
    SkRecorder(const SkRecorder&) = delete;
    SkRecorder(SkRecorder&&) = delete;
    SkRecorder& operator=(const SkRecorder&) = delete;

    enum class Type {
        kCPU,
        kGanesh,
        kGraphite,
    };

    virtual Type type() const = 0;

    


    static SkRecorder* TODO();

    virtual skcpu::Recorder* cpuRecorder() = 0;

protected:
    skia_private::TArray<sk_sp<SkCaptureAsset>> fCapturedPictures;

private:

    






    virtual SkCanvas* makeCaptureCanvas(SkCanvas*) = 0;
    virtual void createCaptureBreakpoint(SkSurface*) = 0;
    virtual void deregisterCaptureCanvas(SkCanvas*) = 0;

    friend class SkSurface_Base; 
};

#endif
