





#include "include/ports/SkFontMgr_fontconfig.h"
#include "src/ports/SkFontMgr_fontconfig_priv.h"

#include "include/core/SkDataTable.h"
#include "include/core/SkFontArguments.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkFontScanner.h"
#include "include/core/SkFontStyle.h"
#include "include/core/SkMatrix.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkScalar.h"
#include "include/core/SkStream.h"
#include "include/core/SkString.h"
#include "include/core/SkTypeface.h"
#include "include/core/SkTypes.h"
#include "include/private/SkDebug.h"
#include "include/private/SkMutex.h"
#include "include/private/SkTArray.h"
#include "include/private/SkTDArray.h"
#include "include/private/SkTemplates.h"
#include "include/private/SkThreadAnnotations.h"
#include "src/core/SkAdvancedTypefaceMetrics.h"
#include "src/core/SkFontDescriptor.h"
#include "src/core/SkLRUCache.h"
#include "src/core/SkOSFile.h"
#include "src/core/SkScalerContext.h"
#include "src/core/SkTHash.h"
#include "src/core/SkTSort.h"
#include "src/core/SkTypefaceCache.h"
#include "src/partition_alloc/raw_ptr.h"
#include "src/ports/SkTypeface_proxy.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <fontconfig/fontconfig.h>
#include <memory>
#include <string.h>
#include <utility>

class SkData;
using namespace skia_private;






#ifndef FC_POSTSCRIPT_NAME
#    define FC_POSTSCRIPT_NAME  "postscriptname"
#endif


















namespace {




static SkMutex& f_c_mutex() {
    static SkMutex& mutex = *(new SkMutex);
    return mutex;
}

class FCLocker {
    inline static constexpr int FontConfigThreadSafeVersion = 21393;

    
    static void lock() SK_NO_THREAD_SAFETY_ANALYSIS {
        if (FcGetVersion() < FontConfigThreadSafeVersion) {
            f_c_mutex().acquire();
        }
    }
    static void unlock() SK_NO_THREAD_SAFETY_ANALYSIS {
        AssertHeld();
        if (FcGetVersion() < FontConfigThreadSafeVersion) {
            f_c_mutex().release();
        }
    }

public:
    FCLocker() { lock(); }
    ~FCLocker() { unlock(); }

    static void AssertHeld() { SkDEBUGCODE(
        if (FcGetVersion() < FontConfigThreadSafeVersion) {
            f_c_mutex().assertHeld();
        }
    ) }
};

} 

template<typename T, void (*D)(T*)> void FcTDestroy(T* t) {
    FCLocker::AssertHeld();
    D(t);
}
template <typename T, T* (*C)(), void (*D)(T*)> class [[nodiscard]] SkAutoFc
    : public SkAutoTCallVProc<T, FcTDestroy<T, D>> {
    using inherited = SkAutoTCallVProc<T, FcTDestroy<T, D>>;
public:
    SkAutoFc() : SkAutoTCallVProc<T, FcTDestroy<T, D>>( C() ) {
        T* obj = this->operator T*();
        SkASSERT_RELEASE(nullptr != obj);
    }
    explicit SkAutoFc(T* obj) : inherited(obj) {}
    SkAutoFc(const SkAutoFc&) = delete;
    SkAutoFc(SkAutoFc&& that) : inherited(std::move(that)) {}
};

typedef SkAutoFc<FcCharSet, FcCharSetCreate, FcCharSetDestroy> SkAutoFcCharSet;
typedef SkAutoFc<FcConfig, FcConfigCreate, FcConfigDestroy> SkAutoFcConfig;
typedef SkAutoFc<FcFontSet, FcFontSetCreate, FcFontSetDestroy> SkAutoFcFontSet;
typedef SkAutoFc<FcLangSet, FcLangSetCreate, FcLangSetDestroy> SkAutoFcLangSet;
typedef SkAutoFc<FcObjectSet, FcObjectSetCreate, FcObjectSetDestroy> SkAutoFcObjectSet;
typedef SkAutoFc<FcPattern, FcPatternCreate, FcPatternDestroy> SkAutoFcPattern;

static bool get_bool(FcPattern* pattern, const char object[], bool missing = false) {
    FcBool value;
    if (FcPatternGetBool(pattern, object, 0, &value) != FcResultMatch) {
        return missing;
    }
    return value;
}

static int get_int(FcPattern* pattern, const char object[], int missing) {
    int value;
    if (FcPatternGetInteger(pattern, object, 0, &value) != FcResultMatch) {
        return missing;
    }
    return value;
}

static const char* get_string(FcPattern* pattern, const char object[], const char* missing = "") {
    FcChar8* value;
    if (FcPatternGetString(pattern, object, 0, &value) != FcResultMatch) {
        return missing;
    }
    return (const char*)value;
}

static const FcMatrix* get_matrix(FcPattern* pattern, const char object[]) {
    FcMatrix* matrix;
    if (FcPatternGetMatrix(pattern, object, 0, &matrix) != FcResultMatch) {
        return nullptr;
    }
    return matrix;
}





void SkFontMgr_fontconfig_priv::remove_weak(FcPattern* pattern, const char object[]) {
    FCLocker::AssertHeld();

    int lastStrongId = -1;
    int numIds;
    for (int id = 0;; ++id) {
        FcValue value;
        FcValueBinding binding;
        FcResult result = FcPatternGetWithBinding(
                pattern, object, id, &value, &binding);
        if (result != FcResultMatch) {
            numIds = id;
            break;
        }

        if (binding != FcValueBindingWeak) {
            lastStrongId = id;
        }
    }

    
    if (lastStrongId < 0) {
        return;
    }

    
    for (int id = lastStrongId + 1; id < numIds; ++id) {
        SkAssertResult(FcPatternRemove(pattern, object, lastStrongId + 1));
    }
}

static int map_range(SkScalar value,
                     SkScalar old_min, SkScalar old_max,
                     SkScalar new_min, SkScalar new_max)
{
    SkASSERT(old_min < old_max);
    SkASSERT(new_min <= new_max);
    return new_min + ((value - old_min) * (new_max - new_min) / (old_max - old_min));
}

struct MapRanges {
    SkScalar old_val;
    SkScalar new_val;
};

static SkScalar map_ranges(SkScalar val, MapRanges const ranges[], int rangesCount) {
    
    if (val < ranges[0].old_val) {
        return ranges[0].new_val;
    }

    
    for (int i = 0; i < rangesCount - 1; ++i) {
        if (val < ranges[i+1].old_val) {
            return map_range(val, ranges[i].old_val, ranges[i+1].old_val,
                                  ranges[i].new_val, ranges[i+1].new_val);
        }
    }

    
    
    return ranges[rangesCount-1].new_val;
}

#ifndef FC_WEIGHT_DEMILIGHT
#define FC_WEIGHT_DEMILIGHT        65
#endif

static SkFontStyle skfontstyle_from_fcpattern(FcPattern* pattern) {
    typedef SkFontStyle SkFS;

    
    static constexpr MapRanges weightRanges[] = {
        { FC_WEIGHT_THIN,       SkFS::kThin_Weight },
        { FC_WEIGHT_EXTRALIGHT, SkFS::kExtraLight_Weight },
        { FC_WEIGHT_LIGHT,      SkFS::kLight_Weight },
        { FC_WEIGHT_DEMILIGHT,  350 },
        { FC_WEIGHT_BOOK,       380 },
        { FC_WEIGHT_REGULAR,    SkFS::kNormal_Weight },
        { FC_WEIGHT_MEDIUM,     SkFS::kMedium_Weight },
        { FC_WEIGHT_DEMIBOLD,   SkFS::kSemiBold_Weight },
        { FC_WEIGHT_BOLD,       SkFS::kBold_Weight },
        { FC_WEIGHT_EXTRABOLD,  SkFS::kExtraBold_Weight },
        { FC_WEIGHT_BLACK,      SkFS::kBlack_Weight },
        { FC_WEIGHT_EXTRABLACK, SkFS::kExtraBlack_Weight },
    };
    SkScalar weight = map_ranges(get_int(pattern, FC_WEIGHT, FC_WEIGHT_REGULAR),
                                 weightRanges, std::size(weightRanges));

    static constexpr MapRanges widthRanges[] = {
        { FC_WIDTH_ULTRACONDENSED, SkFS::kUltraCondensed_Width },
        { FC_WIDTH_EXTRACONDENSED, SkFS::kExtraCondensed_Width },
        { FC_WIDTH_CONDENSED,      SkFS::kCondensed_Width },
        { FC_WIDTH_SEMICONDENSED,  SkFS::kSemiCondensed_Width },
        { FC_WIDTH_NORMAL,         SkFS::kNormal_Width },
        { FC_WIDTH_SEMIEXPANDED,   SkFS::kSemiExpanded_Width },
        { FC_WIDTH_EXPANDED,       SkFS::kExpanded_Width },
        { FC_WIDTH_EXTRAEXPANDED,  SkFS::kExtraExpanded_Width },
        { FC_WIDTH_ULTRAEXPANDED,  SkFS::kUltraExpanded_Width },
    };
    SkScalar width = map_ranges(get_int(pattern, FC_WIDTH, FC_WIDTH_NORMAL),
                                widthRanges, std::size(widthRanges));

    SkFS::Slant slant = SkFS::kUpright_Slant;
    switch (get_int(pattern, FC_SLANT, FC_SLANT_ROMAN)) {
        case FC_SLANT_ROMAN:   slant = SkFS::kUpright_Slant; break;
        case FC_SLANT_ITALIC : slant = SkFS::kItalic_Slant ; break;
        case FC_SLANT_OBLIQUE: slant = SkFS::kOblique_Slant; break;
        default: SkASSERT(false); break;
    }

    return SkFontStyle(SkScalarRoundToInt(weight), SkScalarRoundToInt(width), slant);
}

static void fcpattern_from_skfontstyle(SkFontStyle style, FcPattern* pattern) {
    FCLocker::AssertHeld();

    typedef SkFontStyle SkFS;

    
    static constexpr MapRanges weightRanges[] = {
        { SkFS::kThin_Weight,       FC_WEIGHT_THIN },
        { SkFS::kExtraLight_Weight, FC_WEIGHT_EXTRALIGHT },
        { SkFS::kLight_Weight,      FC_WEIGHT_LIGHT },
        { 350,                      FC_WEIGHT_DEMILIGHT },
        { 380,                      FC_WEIGHT_BOOK },
        { SkFS::kNormal_Weight,     FC_WEIGHT_REGULAR },
        { SkFS::kMedium_Weight,     FC_WEIGHT_MEDIUM },
        { SkFS::kSemiBold_Weight,   FC_WEIGHT_DEMIBOLD },
        { SkFS::kBold_Weight,       FC_WEIGHT_BOLD },
        { SkFS::kExtraBold_Weight,  FC_WEIGHT_EXTRABOLD },
        { SkFS::kBlack_Weight,      FC_WEIGHT_BLACK },
        { SkFS::kExtraBlack_Weight, FC_WEIGHT_EXTRABLACK },
    };
    int weight = map_ranges(style.weight(), weightRanges, std::size(weightRanges));

    static constexpr MapRanges widthRanges[] = {
        { SkFS::kUltraCondensed_Width, FC_WIDTH_ULTRACONDENSED },
        { SkFS::kExtraCondensed_Width, FC_WIDTH_EXTRACONDENSED },
        { SkFS::kCondensed_Width,      FC_WIDTH_CONDENSED },
        { SkFS::kSemiCondensed_Width,  FC_WIDTH_SEMICONDENSED },
        { SkFS::kNormal_Width,         FC_WIDTH_NORMAL },
        { SkFS::kSemiExpanded_Width,   FC_WIDTH_SEMIEXPANDED },
        { SkFS::kExpanded_Width,       FC_WIDTH_EXPANDED },
        { SkFS::kExtraExpanded_Width,  FC_WIDTH_EXTRAEXPANDED },
        { SkFS::kUltraExpanded_Width,  FC_WIDTH_ULTRAEXPANDED },
    };
    int width = map_ranges(style.width(), widthRanges, std::size(widthRanges));

    int slant = FC_SLANT_ROMAN;
    switch (style.slant()) {
        case SkFS::kUpright_Slant: slant = FC_SLANT_ROMAN  ; break;
        case SkFS::kItalic_Slant : slant = FC_SLANT_ITALIC ; break;
        case SkFS::kOblique_Slant: slant = FC_SLANT_OBLIQUE; break;
        default: SkASSERT(false); break;
    }

    FcPatternAddInteger(pattern, FC_WEIGHT, weight);
    FcPatternAddInteger(pattern, FC_WIDTH , width);
    FcPatternAddInteger(pattern, FC_SLANT , slant);
}

class SkTypeface_fontconfig : public SkTypeface_proxy {
public:
    static sk_sp<SkTypeface> Make(SkAutoFcPattern pattern,
                                  SkString sysroot,
                                  SkFontScanner* scanner) {
        SkString resolvedFilename;
        FCLocker lock;
        const char* filename = get_string(pattern, FC_FILE);
        
        if (!sysroot.isEmpty()) {
            resolvedFilename = sysroot;
            resolvedFilename += filename;
            if (sk_exists(resolvedFilename.c_str(), kRead_SkFILE_Flag)) {
                filename = resolvedFilename.c_str();
            }
        }
        
        int ttcIndex = get_int(pattern, FC_INDEX, 0);
        auto realTypeface = scanner->MakeFromStream(SkStream::MakeFromFile(filename),
                                                    SkFontArguments().setCollectionIndex(ttcIndex));
        if (!realTypeface) {
            
            pattern.reset();
            return nullptr;
        }

        SkFontStyle proxyStyle = skfontstyle_from_fcpattern(pattern);
        return sk_sp(new SkTypeface_fontconfig(std::move(realTypeface), std::move(pattern),
                                               proxyStyle, nullptr));
    }

    mutable SkAutoFcPattern fPattern;  
    SkFontStyle fOriginalRealStyle;

protected:
    void onGetFamilyName(SkString* familyName) const override {
        *familyName = get_string(fPattern, FC_FAMILY);
    }

    SkFontStyle onGetFontStyle() const override {
        return SkTypeface::onGetFontStyle();
    }

    void onGetFontDescriptor(SkFontDescriptor* desc, bool* serialize) const override {
        
        FCLocker lock;
        SkTypeface_proxy::onGetFontDescriptor(desc, serialize);
        desc->setFamilyName(get_string(fPattern, FC_FAMILY));
        desc->setFullName(get_string(fPattern, FC_FULLNAME));
        desc->setPostscriptName(get_string(fPattern, FC_POSTSCRIPT_NAME));
        desc->setStyle(this->fontStyle());
        *serialize = false;
    }

    void onFilterRec(SkScalerContextRec* rec) const override {
        
        
        
        
        const FcMatrix* fcMatrix = get_matrix(fPattern, FC_MATRIX);
        bool fcOutline = get_bool(fPattern, FC_OUTLINE, true);
        if (fcOutline && fcMatrix) {
            
            
            SkMatrix fm;
            fm.setAll(fcMatrix->xx,-fcMatrix->xy, 0,
                     -fcMatrix->yx, fcMatrix->yy, 0,
                      0           , 0           , 1);

            SkMatrix sm = rec->getMatrixFrom2x2();
            sm.preConcat(fm);
            rec->fPost2x2[0][0] = sm.getScaleX();
            rec->fPost2x2[0][1] = sm.getSkewX();
            rec->fPost2x2[1][0] = sm.getSkewY();
            rec->fPost2x2[1][1] = sm.getScaleY();
        }
        if (get_bool(fPattern, FC_EMBOLDEN)) {
            rec->fFlags |= SkScalerContext::kEmbolden_Flag;
        }

        SkTypeface_proxy::onFilterRec(rec);
    }
    std::unique_ptr<SkAdvancedTypefaceMetrics> onGetAdvancedMetrics() const override {
        std::unique_ptr<SkAdvancedTypefaceMetrics> info = SkTypeface_proxy::onGetAdvancedMetrics();
        
        if (get_matrix(fPattern, FC_MATRIX) || get_bool(fPattern, FC_EMBOLDEN)) {
            info->fType = SkAdvancedTypefaceMetrics::kOther_Font;
        }
        return info;
    }

    ~SkTypeface_fontconfig() override {
        
        FCLocker lock;
        fPattern.reset();
    }

    sk_sp<SkTypeface> onMakeClone(const SkFontArguments& args) const override {
        sk_sp<SkTypeface> realTypeface = SkTypeface_proxy::onMakeClone(args);
        if (!realTypeface) {
            return nullptr;
        }
        SkAutoFcPattern pattern;
        {
            FCLocker lock;
            FcPatternReference(fPattern);
            pattern.reset(fPattern.get());
        }

        SkFontStyle newRealStyle = realTypeface->fontStyle();
        SkFontStyle originalProxyStyle = skfontstyle_from_fcpattern(pattern);
        SkFontStyle newProxyStyle(
            
            originalProxyStyle.weight() + (newRealStyle.weight() - fOriginalRealStyle.weight()),
            originalProxyStyle.width() + (newRealStyle.width() - fOriginalRealStyle.width()),
            
            newRealStyle.slant() == fOriginalRealStyle.slant() ? originalProxyStyle.slant()
                                                               : newRealStyle.slant());

        return sk_sp(new SkTypeface_fontconfig(std::move(realTypeface), std::move(pattern),
                                               newProxyStyle, &fOriginalRealStyle));
    }

private:
    SkTypeface_fontconfig(sk_sp<SkTypeface> realTypeface, SkAutoFcPattern pattern,
                          const SkFontStyle& proxyStyle, const SkFontStyle* originalRealStyle)
        : SkTypeface_proxy(realTypeface, proxyStyle,
                           FC_PROPORTIONAL != get_int(pattern, FC_SPACING, FC_PROPORTIONAL))
        , fPattern(std::move(pattern))
        , fOriginalRealStyle(originalRealStyle ? *originalRealStyle
                                               : SkTypeface_proxy::onGetFontStyle())
    {}
};

class SkFontMgr_fontconfig : public SkFontMgr {
    mutable SkAutoFcConfig fFC;  
    const SkString fSysroot;
    const sk_sp<SkDataTable> fFamilyNames;
    std::unique_ptr<SkFontScanner> fScanner;

    class StyleSet : public SkFontStyleSet {
    public:
        StyleSet(sk_sp<SkFontMgr_fontconfig> parent, SkAutoFcFontSet fontSet, SkString familyName)
                : fFontMgr(std::move(parent))
                , fFontSet(std::move(fontSet))
                , fFamilyName(std::move(familyName)) {}

        ~StyleSet() override {
            
            FCLocker lock;
            fFontSet.reset();
        }

        int count() override { return fFontSet->nfont; }

        void getStyle(int index, SkFontStyle* style, SkString* styleName) override {
            if (index < 0 || fFontSet->nfont <= index) {
                return;
            }

            FCLocker lock;
            if (style) {
                *style = skfontstyle_from_fcpattern(fFontSet->fonts[index]);
            }
            if (styleName) {
                *styleName = get_string(fFontSet->fonts[index], FC_STYLE);
            }
        }

        sk_sp<SkTypeface> createTypeface(int index) override {
            if (index < 0 || fFontSet->nfont <= index) {
                return nullptr;
            }
            SkAutoFcPattern match([this, &index]() {
                FCLocker lock;
                FcPatternReference(fFontSet->fonts[index]);
                return fFontSet->fonts[index];
            }());
            return fFontMgr->createTypefaceFromFcPattern(std::move(match));
        }

        sk_sp<SkTypeface> matchStyle(const SkFontStyle& style) override {
            SkAutoFcPattern match([this, &style]() {
                FCLocker lock;

                
                
                SkAutoFcPattern pattern;
                FcPatternAddString(pattern, FC_FAMILY, (const FcChar8*)fFamilyName.c_str());
                fcpattern_from_skfontstyle(style, pattern);
                FcConfigSubstitute(fFontMgr->fFC, pattern, FcMatchPattern);
                FcDefaultSubstitute(pattern);

                FcResult result;
                FcFontSet* fontSets[1] = { fFontSet };
                return FcFontSetMatch(fFontMgr->fFC,
                                      fontSets, std::size(fontSets),
                                      pattern, &result);

            }());
            return fFontMgr->createTypefaceFromFcPattern(std::move(match));
        }

    private:
        sk_sp<SkFontMgr_fontconfig> fFontMgr;
        SkAutoFcFontSet fFontSet;
        
        const SkString fFamilyName;
    };

    static bool FindName(const SkTDArray<const char*>& list, const char* str) {
        int count = list.size();
        for (int i = 0; i < count; ++i) {
            if (!strcmp(list[i], str)) {
                return true;
            }
        }
        return false;
    }

    static sk_sp<SkDataTable> GetFamilyNames(FcConfig* fcconfig) {
        FCLocker lock;

        SkTDArray<const char*> names;
        SkTDArray<size_t> sizes;

        static constexpr auto fcNameSet = std::to_array<FcSetName>({FcSetSystem, FcSetApplication});
        for (int setIndex = 0; setIndex < (int)std::size(fcNameSet); ++setIndex) {
            
            FcFontSet* allFonts(FcConfigGetFonts(fcconfig, fcNameSet[setIndex]));
            if (nullptr == allFonts) {
                continue;
            }

            for (int fontIndex = 0; fontIndex < allFonts->nfont; ++fontIndex) {
                FcPattern* current = allFonts->fonts[fontIndex];
                for (int id = 0; ; ++id) {
                    FcChar8* fcFamilyName;
                    FcResult result = FcPatternGetString(current, FC_FAMILY, id, &fcFamilyName);
                    if (FcResultNoId == result) {
                        break;
                    }
                    if (FcResultMatch != result) {
                        continue;
                    }
                    const char* familyName = reinterpret_cast<const char*>(fcFamilyName);
                    if (familyName && !FindName(names, familyName)) {
                        *names.append() = familyName;
                        *sizes.append() = strlen(familyName) + 1;
                    }
                }
            }
        }

        return SkDataTable::MakeCopyArrays((void const *const *)names.begin(),
                                           sizes.begin(), names.size());
    }

    static bool FindByFcPattern(SkTypeface* cached, void* ctx) {
        SkTypeface_fontconfig* cshFace = static_cast<SkTypeface_fontconfig*>(cached);
        FcPattern* ctxPattern = static_cast<FcPattern*>(ctx);
        return FcTrue == FcPatternEqual(cshFace->fPattern, ctxPattern);
    }

    mutable SkMutex fTFCacheMutex;
    mutable SkTypefaceCache fTFCache;
    


    sk_sp<SkTypeface> createTypefaceFromFcPattern(SkAutoFcPattern pattern,
                                                  bool checkAccessible = false) const {
        if (!pattern) {
            return nullptr;
        }
        
        
        SkAutoMutexExclusive ama(fTFCacheMutex);
        sk_sp<SkTypeface> face = [&]() {
            FCLocker lock;
            sk_sp<SkTypeface> face = fTFCache.findByProcAndRef(FindByFcPattern, pattern);
            
            if (face || (checkAccessible && !FontAccessible(pattern))) {
                pattern.reset();
            }
            return face;
        }();
        if (!face && pattern) {
            
            face = SkTypeface_fontconfig::Make(std::move(pattern), fSysroot, fScanner.get());
            if (face) {
                
                fTFCache.add(face);
            }
        }
        return face;
    }

    







    struct FallbackSet {
        SkAutoFcPattern fPattern;  
        
        
        raw_ptr<FcPattern> fBestRanked;
        THashMap<int, sk_sp<SkTypeface>> fTypefaces;  

        ~FallbackSet() {
            
            fTypefaces.reset();
            FCLocker lock;
            fPattern.reset();
        }
    };
    



    struct Coverage {
        TArray<FcPattern*> fFonts;  
        struct CharSet {
            int fFont;
            raw_ptr<FcCharSet> fCharSet;
        };
        TArray<CharSet> fCharSets;  
        THashMap<uint32_t, std::array<int, 256>> fPageClasses;  
        THashSet<uint32_t> fEmptyPages;  
        THashMap<SkString, int> fClassIds;  
        TArray<TArray<FcPattern*>> fClasses;  
        
        THashMap<SkString, FcPattern*> fBestRanked;
    };
    mutable SkMutex fFallbackMutex;
    mutable SkLRUCache<SkString, std::unique_ptr<FallbackSet>> fFallbackSets
            SK_GUARDED_BY(fFallbackMutex);
    mutable Coverage fCoverage SK_GUARDED_BY(fFallbackMutex);

public:
    
    SkFontMgr_fontconfig(FcConfig* config, std::unique_ptr<SkFontScanner> scanner)
            : fFC(config ? config : FcInitLoadConfigAndFonts())
            , fSysroot(reinterpret_cast<const char*>(FcConfigGetSysRoot(fFC)))
            , fFamilyNames(GetFamilyNames(fFC))
            , fScanner(std::move(scanner))
            , fFallbackSets(64) {
        SkASSERT(fScanner);
    }

    ~SkFontMgr_fontconfig() override {
        fFallbackSets.reset();
        fCoverage = {};
        
        FCLocker lock;
        fFC.reset();
    }

protected:
    int onCountFamilies() const override {
        return fFamilyNames->count();
    }

    void onGetFamilyName(int index, SkString* familyName) const override {
        familyName->set(fFamilyNames->atStr(index));
    }

    sk_sp<SkFontStyleSet> onCreateStyleSet(int index) const override {
        return this->onMatchFamily(fFamilyNames->atStr(index));
    }

    


    static bool AnyStringMatching(FcPattern* font, FcPattern* pattern, const char* object) {
        auto getStrings = [](FcPattern* p, const char* object, STArray<32, FcChar8*>& strings) {
            
            static constexpr const int maxId = 65536;
            for (int patternId = 0; patternId < maxId; ++patternId) {
                FcChar8* patternString;
                FcResult result = FcPatternGetString(p, object, patternId, &patternString);
                if (result == FcResultNoId) {
                    break;
                }
                if (result == FcResultMatch) {
                    strings.push_back(patternString);
                }
            }
        };
        auto compareStrings = [](FcChar8* a, FcChar8* b) -> bool {
            return FcStrCmpIgnoreCase(a, b) < 0;
        };

        STArray<32, FcChar8*> fontStrings;
        STArray<32, FcChar8*> patternStrings;
        getStrings(font, object, fontStrings);
        getStrings(pattern, object, patternStrings);

        SkTQSort(fontStrings.begin(), fontStrings.end(), compareStrings);
        SkTQSort(patternStrings.begin(), patternStrings.end(), compareStrings);

        FcChar8** fontString = fontStrings.begin();
        FcChar8** patternString = patternStrings.begin();
        while (fontString != fontStrings.end() && patternString != patternStrings.end()) {
            int cmp = FcStrCmpIgnoreCase(*fontString, *patternString);
            if (cmp < 0) {
                ++fontString;
            } else if (cmp > 0) {
                ++patternString;
            } else {
                return true;
            }
        }
        return false;
    }

    bool FontAccessible(FcPattern* font) const {
        
        const char* filename = get_string(font, FC_FILE, nullptr);
        if (nullptr == filename) {
            return false;
        }

        
        
        
        
        
        
        
        
        
        if (!fSysroot.isEmpty()) {
            SkString resolvedFilename;
            resolvedFilename = fSysroot;
            resolvedFilename += filename;
            if (sk_exists(resolvedFilename.c_str(), kRead_SkFILE_Flag)) {
                auto&& file(SkData::MakeFromFileName(resolvedFilename.c_str()));
                return file && fScanner->scanFile(SkMemoryStream::Make(file).get(), nullptr);
            }
        }
        if (sk_exists(filename, kRead_SkFILE_Flag)) {
            auto&& file(SkData::MakeFromFileName(filename));
            return file && fScanner->scanFile(SkMemoryStream::Make(file).get(), nullptr);
        }
        return false;
    }

    static bool FontFamilyNameMatches(FcPattern* font, FcPattern* pattern) {
        return AnyStringMatching(font, pattern, FC_FAMILY);
    }

    static bool FontContainsCharacter(FcPattern* font, uint32_t character) {
        FcResult result;
        FcCharSet* matchCharSet;
        for (int charSetId = 0; ; ++charSetId) {
            result = FcPatternGetCharSet(font, FC_CHARSET, charSetId, &matchCharSet);
            if (FcResultNoId == result) {
                break;
            }
            if (FcResultMatch != result) {
                continue;
            }
            if (FcCharSetHasChar(matchCharSet, character)) {
                return true;
            }
        }
        return false;
    }

    sk_sp<SkFontStyleSet> onMatchFamily(const char familyName[]) const override {
        if (!familyName) {
            return nullptr;
        }
        FCLocker lock;

        SkAutoFcPattern pattern;
        FcPatternAddString(pattern, FC_FAMILY, (const FcChar8*)familyName);
        FcConfigSubstitute(fFC, pattern, FcMatchPattern);
        FcDefaultSubstitute(pattern);

        FcPattern* matchPattern;
        SkAutoFcPattern strongPattern(nullptr);
        if (familyName) {
            strongPattern.reset(FcPatternDuplicate(pattern));
            SkFontMgr_fontconfig_priv::remove_weak(strongPattern, FC_FAMILY);
            matchPattern = strongPattern;
        } else {
            matchPattern = pattern;
        }

        SkAutoFcFontSet matches;
        
        
        
        static constexpr auto fcNameSet = std::to_array<FcSetName>({FcSetSystem, FcSetApplication});
        for (int setIndex = 0; setIndex < (int)std::size(fcNameSet); ++setIndex) {
            
            FcFontSet* allFonts(FcConfigGetFonts(fFC, fcNameSet[setIndex]));
            if (nullptr == allFonts) {
                continue;
            }

            for (int fontIndex = 0; fontIndex < allFonts->nfont; ++fontIndex) {
                FcPattern* font = allFonts->fonts[fontIndex];
                if (FontFamilyNameMatches(font, matchPattern) && FontAccessible(font)) {
                    FcFontSetAdd(matches, FcFontRenderPrepare(fFC, pattern, font));
                }
            }
        }

        return sk_sp<SkFontStyleSet>(
                new StyleSet(sk_ref_sp(this), std::move(matches), SkString(familyName)));
    }

    sk_sp<SkTypeface> onMatchFamilyStyle(const char familyName[],
                                         const SkFontStyle& style) const override
    {
        SkAutoFcPattern font([this, &familyName, &style]() {
            FCLocker lock;

            SkAutoFcPattern pattern;
            FcPatternAddString(pattern, FC_FAMILY, (const FcChar8*)familyName);
            fcpattern_from_skfontstyle(style, pattern);
            FcConfigSubstitute(fFC, pattern, FcMatchPattern);
            FcDefaultSubstitute(pattern);

            
            
            
            
            
            
            
            
            FcPattern* matchPattern;
            SkAutoFcPattern strongPattern(nullptr);
            if (familyName) {
                strongPattern.reset(FcPatternDuplicate(pattern));
                SkFontMgr_fontconfig_priv::remove_weak(strongPattern, FC_FAMILY);
                matchPattern = strongPattern;
            } else {
                matchPattern = pattern;
            }

            FcResult result;
            SkAutoFcPattern font(FcFontMatch(fFC, pattern, &result));
            if (!font || !FontFamilyNameMatches(font, matchPattern) || !FontAccessible(font)) {
                font.reset();
            }
            return font;
        }());
        return createTypefaceFromFcPattern(std::move(font));
    }

    sk_sp<SkTypeface> onMatchFamilyStyleCharacter(const char familyName[],
                                                  const SkFontStyle& style,
                                                  const char* bcp47[],
                                                  int bcp47Count,
                                                  SkUnichar character) const override
    {
        
        SkString key = SkStringPrintf("%d,%d,%d,%d,",
                                      style.weight(),
                                      style.width(),
                                      static_cast<int>(style.slant()),
                                      familyName ? 1 : 0);
        if (familyName) {
            key.append(familyName, strlen(familyName) + 1);
        }
        for (int i = 0; i < bcp47Count; ++i) {
            key.append(bcp47[i], strlen(bcp47[i]) + 1);
        }

        SkAutoMutexExclusive ama(fFallbackMutex);
        std::unique_ptr<FallbackSet>* set = fFallbackSets.find(key);
        if (!set) {
            set = fFallbackSets.insert(key,
                                       this->makeFallbackSet(familyName, style, bcp47, bcp47Count));
        }

        SkAutoFcPattern font(nullptr);
        int classId;
        {
            FCLocker lock;
            classId = this->coverageClass(character);
            if (classId == 0) {
                return nullptr;
            }
            if (sk_sp<SkTypeface>* typeface = (*set)->fTypefaces.find(classId)) {
                return *typeface;
            }
            
            
            TArray<FcPattern*>& fonts = fCoverage.fClasses[classId];
            FcFontSet classSet = {fonts.size(), fonts.size(), fonts.data()};
            FcPattern* bestRanked = (*set)->fBestRanked;
            FcFontSet bestSet = {1, 1, &bestRanked};
            FcFontSet* sets[] = {&classSet, &bestSet};
            SkAutoFcPattern pattern(FcPatternDuplicate((*set)->fPattern));
            SkAutoFcCharSet charSet;
            FcCharSetAddChar(charSet, character);
            FcPatternAddCharSet(pattern, FC_CHARSET, charSet);
            FcResult result;
            font.reset(FcFontSetMatch(fFC, sets, (*set)->fBestRanked ? 2 : 1, pattern, &result));
            if (!font || !FontContainsCharacter(font, character)) {
                font.reset();
            }
        }
        sk_sp<SkTypeface> typeface = this->createTypefaceFromFcPattern(std::move(font), true);
        (*set)->fTypefaces.set(classId, typeface);
        return typeface;
    }

    
    int coverageClass(SkUnichar character) const SK_REQUIRES(fFallbackMutex) {
        FCLocker::AssertHeld();
        if (fCoverage.fClasses.empty()) {
            fCoverage.fClasses.push_back();
            for (FcSetName setName : {FcSetSystem, FcSetApplication}) {
                FcFontSet* fonts = FcConfigGetFonts(fFC, setName);
                for (int i = 0; fonts && i < fonts->nfont; ++i) {
                    FcCharSet* charSet;
                    for (int id = 0; FcPatternGetCharSet(fonts->fonts[i], FC_CHARSET, id,
                                                         &charSet) == FcResultMatch; ++id) {
                        fCoverage.fCharSets.push_back({fCoverage.fFonts.size(), charSet});
                    }
                    fCoverage.fFonts.push_back(fonts->fonts[i]);
                }
            }
        }

        uint32_t page = static_cast<uint32_t>(character) >> 8;
        
        
        if (page > 0x10FF) {
            return 0;
        }
        if (std::array<int, 256>* classes = fCoverage.fPageClasses.find(page)) {
            return (*classes)[character & 0xFF];
        }
        if (fCoverage.fEmptyPages.contains(page)) {
            return 0;
        }
        
        TArray<std::array<FcChar32, FC_CHARSET_MAP_SIZE>> maps;
        maps.push_back_n(fCoverage.fFonts.size(), std::array<FcChar32, FC_CHARSET_MAP_SIZE>{});
        bool found = false;
        for (const Coverage::CharSet& charSet : fCoverage.fCharSets) {
            FcChar32 map[FC_CHARSET_MAP_SIZE];
            
            FcChar32 next = page << 8;
            if (FcCharSetNextPage(charSet.fCharSet, map, &next) == page << 8) {
                found = true;
                for (int i = 0; i < FC_CHARSET_MAP_SIZE; ++i) {
                    maps[charSet.fFont][i] |= map[i];
                }
            }
        }
        if (!found) {
            fCoverage.fEmptyPages.add(page);
            return 0;
        }
        
        std::array<FcChar32, FC_CHARSET_MAP_SIZE> changes = {};
        for (const std::array<FcChar32, FC_CHARSET_MAP_SIZE>& map : maps) {
            for (int i = 0; i < FC_CHARSET_MAP_SIZE; ++i) {
                changes[i] |= map[i] ^ (map[i] << 1 | (i > 0 ? map[i - 1] >> 31 : 0));
            }
        }
        std::array<int, 256> classes;
        TArray<FcPattern*> fonts;
        for (int i = 0; i < 256; ++i) {
            if (i > 0 && !(changes[i / 32] & (1u << (i % 32)))) {
                classes[i] = classes[i - 1];
                continue;
            }
            fonts.clear();
            for (int font = 0; font < maps.size(); ++font) {
                if (maps[font][i / 32] & (1u << (i % 32))) {
                    fonts.push_back(fCoverage.fFonts[font]);
                }
            }
            SkString fontsKey(reinterpret_cast<const char*>(fonts.data()),
                              fonts.size() * sizeof(FcPattern*));
            int* id = fCoverage.fClassIds.find(fontsKey);
            if (!id) {
                int newId = fonts.empty() ? 0 : fCoverage.fClasses.size();
                id = fCoverage.fClassIds.set(fontsKey, newId);
                if (*id) {
                    fCoverage.fClasses.push_back(fonts);
                }
            }
            classes[i] = *id;
        }
        return (*fCoverage.fPageClasses.set(page, classes))[character & 0xFF];
    }

    std::unique_ptr<FallbackSet> makeFallbackSet(const char familyName[],
                                                 const SkFontStyle& style,
                                                 const char* bcp47[],
                                                 int bcp47Count) const
            SK_REQUIRES(fFallbackMutex) {
        FCLocker lock;
        auto set = std::make_unique<FallbackSet>();

        FcPattern* pattern = set->fPattern;
        if (familyName) {
            FcValue familyNameValue;
            familyNameValue.type = FcTypeString;
            familyNameValue.u.s = reinterpret_cast<const FcChar8*>(familyName);
            FcPatternAddWeak(pattern, FC_FAMILY, familyNameValue, FcFalse);
        }
        fcpattern_from_skfontstyle(style, pattern);

        if (bcp47Count > 0) {
            SkASSERT(bcp47);
            SkAutoFcLangSet langSet;
            for (int i = bcp47Count; i --> 0;) {
                FcLangSetAdd(langSet, (const FcChar8*)bcp47[i]);
            }
            FcPatternAddLangSet(pattern, FC_LANG, langSet);
        }

        FcConfigSubstitute(fFC, pattern, FcMatchPattern);
        FcDefaultSubstitute(pattern);

        
        SkAutoFcObjectSet ranked;
        for (const char* object : {"hash", "file", "fontwrapper", "fontformat", "variable",
                                   "namedinstance", "scalable", "color", "foundry"}) {
            FcObjectSetAdd(ranked, object);
        }
        SkAutoFcPattern rankedPattern(FcPatternFilter(pattern, ranked));
        FcChar8* name = FcNameUnparse(rankedPattern);
        SkString rankedKey(name ? reinterpret_cast<const char*>(name) : "");
        FcStrFree(name);
        
        FcPattern** best = fCoverage.fBestRanked.find(rankedKey);
        if (!best) {
            FcFontSet* sets[] = {FcConfigGetFonts(fFC, FcSetSystem),
                                 FcConfigGetFonts(fFC, FcSetApplication)};
            FcResult result;
            SkAutoFcFontSet sorted(FcFontSetSort(fFC, sets, std::size(sets), rankedPattern,
                                                 FcFalse, nullptr, &result));
            best = fCoverage.fBestRanked.set(
                    rankedKey, sorted && sorted->nfont > 0 ? sorted->fonts[0] : nullptr);
        }
        set->fBestRanked = *best;
        return set;
    }

    sk_sp<SkTypeface> onMakeFromStreamIndex(std::unique_ptr<SkStreamAsset> stream,
                                            int ttcIndex) const override {
        return this->makeFromStream(std::move(stream),
                                    SkFontArguments().setCollectionIndex(ttcIndex));
    }

    sk_sp<SkTypeface> onMakeFromStreamArgs(std::unique_ptr<SkStreamAsset> stream,
                                           const SkFontArguments& args) const override {
        const size_t length = stream->getLength();
        if (length <= 0 || (1u << 30) < length) {
            return nullptr;
        }

        return fScanner->MakeFromStream(std::move(stream), args);
    }

    sk_sp<SkTypeface> onMakeFromData(sk_sp<SkData> data, int ttcIndex) const override {
        return this->makeFromStream(std::make_unique<SkMemoryStream>(std::move(data)), ttcIndex);
    }

    sk_sp<SkTypeface> onMakeFromFile(const char path[], int ttcIndex) const override {
        return this->makeFromStream(SkStream::MakeFromFile(path), ttcIndex);
    }

    sk_sp<SkTypeface> onLegacyMakeTypeface(const char familyName[], SkFontStyle style) const override {
        sk_sp<SkTypeface> typeface(this->matchFamilyStyle(familyName, style));
        if (typeface) {
            return typeface;
        }

        return sk_sp<SkTypeface>(this->matchFamilyStyle(nullptr, style));
    }
};

sk_sp<SkFontMgr> SkFontMgr_New_FontConfig(FcConfig* fc, std::unique_ptr<SkFontScanner> scanner) {
    return sk_make_sp<SkFontMgr_fontconfig>(fc, std::move(scanner));
}
