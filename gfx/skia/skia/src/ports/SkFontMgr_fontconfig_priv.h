






#ifndef SkFontMgr_fontconfig_priv_DEFINED
#define SkFontMgr_fontconfig_priv_DEFINED

#include <fontconfig/fontconfig.h>


class SkFontMgr_fontconfig_priv {
public:
    static void remove_weak(FcPattern* pattern, const char object[]);
};

#endif  
