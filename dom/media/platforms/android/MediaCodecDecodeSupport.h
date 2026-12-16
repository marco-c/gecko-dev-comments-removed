



#ifndef DOM_MEDIA_PLATFORMS_ANDROID_MEDIACODECDECODESUPPORT_H_
#define DOM_MEDIA_PLATFORMS_ANDROID_MEDIACODECDECODESUPPORT_H_

#include "MediaCodecsSupport.h"
#include "mozilla/Maybe.h"
#include "nsString.h"
#include "nsTArray.h"

namespace mozilla {

class VideoInfo;

namespace media {

struct MediaCodecDecoderInfo {
  nsCString mName;
  bool mHardware = false;
  bool mSupportsFormat = false;
};





Maybe<nsTArray<MediaCodecDecoderInfo>> EnumerateMediaCodecDecoders(
    const VideoInfo& aInfo, float aFramerate);





Maybe<DecodeSupportSet> QueryMediaCodecDecodeSupport(const VideoInfo& aInfo,
                                                     float aFramerate);

}  
}  

#endif  
