






#ifndef SkPicturePriv_DEFINED
#define SkPicturePriv_DEFINED

#include "include/core/SkFourByteTag.h"
#include "include/core/SkPicture.h"
#include "include/core/SkRefCnt.h"

#include "include/private/SkNoncopyable.h"
#include "include/private/SkTemplates.h"

#include <atomic>
#include <cstdint>

class SkBBoxHierarchy;
class SkReadBuffer;
class SkRecord;
class SkStream;
class SkWriteBuffer;
struct SkPictInfo;

class SkPicturePriv {
public:
    static sk_sp<SkPicture> MakePicture(const SkRect& cull,
                                        sk_sp<const SkRecord> record,
                                        std::unique_ptr<const SkSnapshotArray> drawablePicts,
                                        sk_sp<const SkBBoxHierarchy> bbh,
                                        size_t approxBytesUsedBySubPictures);

    static sk_sp<SkPicture> MakeEmptyPicture();

    








    static constexpr int kDefaultRecursionLimit = 100;
    static sk_sp<SkPicture> MakeFromBuffer(SkReadBuffer& buffer);

    


    static void Flatten(const sk_sp<const SkPicture> , SkWriteBuffer& buffer);

    static const SkRecord* GetRecord(const SkPicture* pic) {
        return pic ? pic->fRecord.get() : nullptr;
    }

    static int ApproximateOpCount(const SkPicture* pic, int depth = 0, bool nested = false);

    static uint64_t MakeSharedID(uint32_t pictureID) {
        uint64_t sharedID = SkSetFourByteTag('p', 'i', 'c', 't');
        return (sharedID << 32) | pictureID;
    }

    static void AddedToCache(const SkPicture* pic) {
        if (pic) {
            pic->fAddedToCache.store(true);
        }
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    

    enum Version {
        kPictureShaderFilterParam_Version   = 82,
        kMatrixImageFilterSampling_Version  = 83,
        kImageFilterImageSampling_Version   = 84,
        kNoFilterQualityShaders_Version     = 85,
        kVerticesRemoveCustomData_Version   = 86,
        kSkBlenderInSkPaint                 = 87,
        kBlenderInEffects                   = 88,
        kNoExpandingClipOps                 = 89,
        kBackdropScaleFactor                = 90,
        kRawImageShaders                    = 91,
        kAnisotropicFilter                  = 92,
        kBlend4fColorFilter                 = 93,
        kNoShaderLocalMatrix                = 94,
        kShaderImageFilterSerializeShader   = 95,
        kRevampMagnifierFilter              = 96,
        kRuntimeImageFilterSampleRadius     = 97,
        kCombineBlendArithmeticFilters      = 98,
        kRemoveLegacyMagnifierFilter        = 99,
        kDropShadowImageFilterComposition   = 100,
        kCropImageFilterSupportsTiling      = 101,
        kConvolutionImageFilterTilingUpdate = 102,
        kRemoveDeprecatedCropRect           = 103,
        kMultipleFiltersOnSaveLayer         = 104,
        kUnclampedMatrixColorFilter         = 105,
        kSaveLayerBackdropTileMode          = 106,
        kCombineColorShaders                = 107,
        kSerializeStableKeys                = 108,
        kWorkingColorSpaceOutput            = 109,
        kRuntimeImageFilterRestrictedOutput = 110,

        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        kMin_Version     = kPictureShaderFilterParam_Version,
        kCurrent_Version = kRuntimeImageFilterRestrictedOutput
    };
};

bool SkPicture_StreamIsSKP(SkStream*, SkPictInfo*);

class SkSnapshotArray : ::SkNoncopyable {
public:
    SkSnapshotArray(const SkPicture* pics[], int count) : fPics(pics), fCount(count) {
        for (int i = 0; i < fCount; i++) SkASSERT(pics[i]);
    }
    ~SkSnapshotArray() {
        for (int i = 0; i < fCount; i++) {
            fPics[i]->unref();
        }
    }

    const SkPicture* const* begin() const { return fPics; }
    const SkPicture* at(int i) const {
        SkASSERT(0 <= i && i < fCount);
        return fPics[i];
    }
    int count() const { return fCount; }

private:
    skia_private::AutoTMalloc<const SkPicture*> fPics;
    int fCount;
};
#endif
