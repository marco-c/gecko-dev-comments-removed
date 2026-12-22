





#include "src/cpu/Recorder.h"

#include "include/core/SkTypes.h"
#include "src/capture/SkCaptureManager.h"

#include <memory>

namespace skcpu {

Recorder* Recorder::TODO() {
    static Recorder* gRecorder = std::make_unique<Recorder>().release();
    return gRecorder;
}

void Recorder::createCaptureBreakpoint(SkSurface*) {}

}  
