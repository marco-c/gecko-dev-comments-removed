



#ifndef DDLogCategory_h_
#define DDLogCategory_h_

#include "mozilla/DefineEnum.h"

namespace mozilla {



MOZ_DEFINE_ENUM_CLASS(DDLogCategory,
                      (_Construction, _DerivedConstruction, _Destruction, _Link,
                       _Unlink, Property, Event, API, Log, MozLogError,
                       MozLogWarning, MozLogInfo, MozLogDebug, MozLogVerbose));



const char* ToShortString(DDLogCategory aCategory);


const char* ToLongString(DDLogCategory aCategory);

}  

#endif  
