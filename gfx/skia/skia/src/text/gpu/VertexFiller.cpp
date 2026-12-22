






#include "src/text/gpu/VertexFiller.h"

#include "include/core/SkMatrix.h"
#include "include/core/SkPoint.h"
#include "include/core/SkRect.h"
#include "include/core/SkScalar.h"
#include "include/core/SkTypes.h"
#include "src/core/SkReadBuffer.h"
#include "src/core/SkWriteBuffer.h"
#include "src/gpu/MaskFormat.h"
#include "src/text/gpu/SubRunAllocator.h"
#include "src/text/gpu/SubRunContainer.h"

#include <cmath>
#include <optional>

using MaskFormat = skgpu::MaskFormat;

namespace sktext::gpu {

bool VertexFiller::ValidDirectPosition(SkPoint pt) {
    
    
    
    
    
    return pt.isFinite() &&
           std::abs(pt.x()) <= kMaxDirectCoord && std::abs(pt.y()) <= kMaxDirectCoord &&
           SkScalarIsInt(pt.x()) && SkScalarIsInt(pt.y());
}

VertexFiller::VertexFiller(MaskFormat maskFormat,
                           const SkMatrix& creationMatrix,
                           SkRect creationBounds,
                           SkSpan<const SkPoint> leftTop,
                           bool canDrawDirect)
        : fMaskFormat{maskFormat}
        , fCanDrawDirect{canDrawDirect}
        , fCreationMatrix{creationMatrix}
        , fCreationBounds{creationBounds}
        , fLeftTop{leftTop} {}

VertexFiller VertexFiller::Make(MaskFormat maskType,
                                const SkMatrix &creationMatrix,
                                SkRect creationBounds,
                                SkSpan<const SkPoint> positions,
                                SubRunAllocator *alloc,
                                FillerType fillerType) {
    SkSpan<SkPoint> leftTop = alloc->makePODSpan<SkPoint>(positions);
#if defined(SK_DEBUG)
    if (fillerType == kIsDirect) {
        for (const SkPoint& pt : leftTop) {
            SkASSERT(ValidDirectPosition(pt));
        }
    }
#endif
    return VertexFiller{
            maskType, creationMatrix, creationBounds, leftTop, fillerType == kIsDirect};
}

SkMatrix VertexFiller::viewDifference(const SkMatrix &positionMatrix) const {
    if (SkMatrix inverse; fCreationMatrix.invert(&inverse)) {
        return SkMatrix::Concat(positionMatrix, inverse);
    }
    return SkMatrix::I();
}




std::tuple<bool, SkVector> VertexFiller::CanUseDirect(
        const SkMatrix& creationMatrix, const SkMatrix& positionMatrix) {
    
    
    
    if (!creationMatrix.isFinite() || !positionMatrix.isFinite() ||
        creationMatrix.hasPerspective() || positionMatrix.hasPerspective() ||
        creationMatrix.getScaleX() != positionMatrix.getScaleX() ||
        creationMatrix.getScaleY() != positionMatrix.getScaleY() ||
        creationMatrix.getSkewX()  != positionMatrix.getSkewX()  ||
        creationMatrix.getSkewY()  != positionMatrix.getSkewY()) {
        return {false, {0, 0}};
    }

    
    
    
    
    
    
    const double dx = (double)positionMatrix.getTranslateX() - creationMatrix.getTranslateX();
    const double dy = (double)positionMatrix.getTranslateY() - creationMatrix.getTranslateY();
    const SkVector offset = {(float)dx, (float)dy};
    if ((double)offset.x() != dx || (double)offset.y() != dy || !ValidDirectPosition(offset)) {
        return {false, {0, 0}};
    }
    return {true, offset};
}

bool VertexFiller::isLCD() const { return fMaskFormat == MaskFormat::kA565; }




std::tuple<bool, SkRect> VertexFiller::deviceRectAndCheckTransform(
            const SkMatrix &positionMatrix) const {
    if (fCanDrawDirect) {
        const auto [directDrawCompatible, offset] = CanUseDirect(fCreationMatrix, positionMatrix);

        if (directDrawCompatible) {
            return {true, fCreationBounds.makeOffset(offset)};
        }
    }

    if (SkMatrix inverse; fCreationMatrix.invert(&inverse)) {
        SkMatrix viewDifference = SkMatrix::Concat(positionMatrix, inverse);
        return {false, viewDifference.mapRect(fCreationBounds)};
    }

    
    return {false, SkRect::MakeEmpty()};
}

std::tuple<SkRect, SkMatrix> VertexFiller::boundsAndDeviceMatrix(const SkMatrix& localToDevice,
                                                                 SkPoint drawOrigin,
                                                                 bool supportBilerpAtlas) const {
    
    
    
    
    
    
    SkMatrix positionMatrix = localToDevice;
    positionMatrix.preTranslate(drawOrigin.x(), drawOrigin.y());

    if (auto [directDrawCompatible, offset] = CanUseDirect(fCreationMatrix, positionMatrix);
        directDrawCompatible) {
        
        
        return {fCreationBounds, SkMatrix::Translate(offset)};
    }

    if (fCanDrawDirect && !supportBilerpAtlas) {
        
        
        
        return {SkRect::MakeEmpty(), SkMatrix::I()};
    }

    
    
    const std::optional<SkMatrix> inverse = fCreationMatrix.invert();
    if (!inverse) {
        return {SkRect::MakeEmpty(), SkMatrix::I()};
    }
    return {fCreationBounds, SkMatrix::Concat(positionMatrix, *inverse)};
}

}  
