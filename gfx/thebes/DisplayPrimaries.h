





#ifndef GFX_DISPLAY_PRIMARIES_H
#define GFX_DISPLAY_PRIMARIES_H

#include "qcms.h"

namespace mozilla::gfx {



struct DisplayPrimaries {
  qcms_CIE_xyYTRIPLE mRGB;
  qcms_CIE_xyY mWhite;
};






bool AreDisplayPrimariesPlausible(const DisplayPrimaries& aPrimaries);





bool DisplayExtendsBeyondSRGB(const qcms_CIE_xyYTRIPLE& aPrimaries);



struct WaylandOutputDescription {
  DisplayPrimaries mPrimaries;
  float mGamma;
};

}  

#endif  
