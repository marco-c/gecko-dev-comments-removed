






#include "include/effects/SkImageFilters.h"

#include "include/core/SkData.h"
#include "include/core/SkFlattenable.h"
#include "include/core/SkImageFilter.h"
#include "include/core/SkRect.h"
#include "include/core/SkRefCnt.h"
#include "include/core/SkScalar.h"
#include "include/core/SkShader.h"
#include "include/core/SkSize.h"
#include "include/core/SkSpan.h"
#include "include/core/SkString.h"
#include "include/effects/SkRuntimeEffect.h"
#include "include/private/SkAssert.h"
#include "include/private/SkTArray.h"
#include "include/private/SkTo.h"
#include "src/core/SkImageFilterTypes.h"
#include "src/core/SkImageFilter_Base.h"
#include "src/core/SkPicturePriv.h"
#include "src/core/SkReadBuffer.h"
#include "src/core/SkRectPriv.h"
#include "src/core/SkRuntimeEffectPriv.h"
#include "src/core/SkSpinlock.h"
#include "src/core/SkWriteBuffer.h"

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

using namespace skia_private;


class SkRuntimeImageFilter final : public SkImageFilter_Base {
public:
    SkRuntimeImageFilter(const SkRuntimeShaderBuilder& builder,
                         float maxSampleRadius,
                         SkSpan<const std::string_view> childShaderNames,
                         SkSpan<const sk_sp<SkImageFilter>> inputs,
                         bool restrictOutputToInputBounds)
            : SkImageFilter_Base(inputs)
            , fRuntimeEffectBuilder(builder)
            , fMaxSampleRadius(maxSampleRadius)
            , fRestrictOutputToInputBounds(restrictOutputToInputBounds) {
        SkASSERT(maxSampleRadius >= 0.f);
        SkASSERT(childShaderNames.size() == inputs.size());
        fChildShaderNames.reserve_exact(SkToInt(childShaderNames.size()));
        for (std::string_view name : childShaderNames) {
            fChildShaderNames.push_back(SkString(name));
        }
    }

    SkRect computeFastBounds(const SkRect& src) const override;

protected:
    void flatten(SkWriteBuffer&) const override;

private:
    friend void ::SkRegisterRuntimeImageFilterFlattenable();
    SK_FLATTENABLE_HOOKS(SkRuntimeImageFilter)

    bool onAffectsTransparentBlack() const override { return !fRestrictOutputToInputBounds; }
    
    
    
    MatrixCapability onGetCTMCapability() const override { return MatrixCapability::kTranslate; }

    skif::FilterResult onFilterImage(const skif::Context&) const override;

    skif::LayerSpace<SkIRect> onGetInputLayerBounds(
            const skif::Mapping& mapping,
            const skif::LayerSpace<SkIRect>& desiredOutput,
            std::optional<skif::LayerSpace<SkIRect>> contentBounds) const override;

    std::optional<skif::LayerSpace<SkIRect>> onGetOutputLayerBounds(
            const skif::Mapping& mapping,
            std::optional<skif::LayerSpace<SkIRect>> contentBounds) const override;

    skif::LayerSpace<SkIRect> applyMaxSampleRadius(
            const skif::Mapping& mapping,
            skif::LayerSpace<SkIRect> bounds) const {
        skif::LayerSpace<SkISize> maxSampleRadius = mapping.paramToLayer(
                skif::ParameterSpace<SkSize>({fMaxSampleRadius, fMaxSampleRadius})).ceil();
        bounds.outset(maxSampleRadius);
        return bounds;
    }

    mutable SkSpinlock fRuntimeEffectLock;
    mutable SkRuntimeShaderBuilder fRuntimeEffectBuilder;
    STArray<1, SkString> fChildShaderNames;
    float fMaxSampleRadius;
    bool fRestrictOutputToInputBounds;
};

sk_sp<SkImageFilter> SkImageFilters::RuntimeShader(const SkRuntimeShaderBuilder& builder,
                                                   SkScalar sampleRadius,
                                                   std::string_view childShaderName,
                                                   sk_sp<SkImageFilter> input,
                                                   bool restrictOutputToInputBounds) {
    
    
    if (childShaderName.empty()) {
        auto children = builder.effect()->children();
        if (children.size() != 1) {
            return nullptr;
        }
        childShaderName = children.front().name;
    }

    return SkImageFilters::RuntimeShader(builder, sampleRadius, SkSpanFromRef(childShaderName),
                                         SkSpanFromRef(input), restrictOutputToInputBounds);
}

sk_sp<SkImageFilter> SkImageFilters::RuntimeShader(const SkRuntimeShaderBuilder& builder,
                                                   SkScalar maxSampleRadius,
                                                   SkSpan<const std::string_view> childShaderNames,
                                                   SkSpan<const sk_sp<SkImageFilter>> inputs,
                                                   bool restrictOutputToInputBounds) {
    if (maxSampleRadius < 0.f) {
        return nullptr; 
    }
    if (childShaderNames.size() != inputs.size()) {
        return nullptr; 
    }

    auto child_is_shader = [](const SkRuntimeEffect::Child* child) {
        return child && child->type == SkRuntimeEffect::ChildType::kShader;
    };

    for (size_t i = 0; i < childShaderNames.size(); i++) {
        std::string_view name = childShaderNames[i];
        
        if (name.empty() || !child_is_shader(builder.effect()->findChild(name))) {
            return nullptr;
        }

        
        for (size_t j = 0; j < i; j++) {
            if (name == childShaderNames[j]) {
                return nullptr;
            }
        }
    }

    return sk_sp<SkImageFilter>(new SkRuntimeImageFilter(builder, maxSampleRadius, childShaderNames,
                                                         inputs, restrictOutputToInputBounds));
}

sk_sp<SkImageFilter> SkImageFilters::RuntimeShader(const SkRuntimeShaderBuilder& builder,
                                                   SkScalar maxSampleRadius,
                                                   std::string_view childShaderNames[],
                                                   const sk_sp<SkImageFilter> inputs[],
                                                   int inputCount,
                                                   bool restrictOutputToInputBounds) {
    if (inputCount < 0) {
        return nullptr; 
    }
    
    return SkImageFilters::RuntimeShader(
            builder,
            maxSampleRadius,
            SK_UNSAFE_TODO(SkSpan<const std::string_view>(childShaderNames, inputCount)),
            SK_UNSAFE_TODO(SkSpan<const sk_sp<SkImageFilter>>(inputs, inputCount)),
            restrictOutputToInputBounds);
}

void SkRegisterRuntimeImageFilterFlattenable() {
    SK_REGISTER_FLATTENABLE(SkRuntimeImageFilter);
}

sk_sp<SkFlattenable> SkRuntimeImageFilter::CreateProc(SkReadBuffer& buffer) {
    
    SK_IMAGEFILTER_UNFLATTEN_COMMON(common, -1);
    if (common.cropRect()) {
        return nullptr;
    }

    
    if (!buffer.validate(buffer.allowSkSL())) {
        return nullptr;
    }

    SkString sksl;
    buffer.readString(&sksl);
    auto effect = SkMakeCachedRuntimeEffect(SkRuntimeEffect::MakeForShader, std::move(sksl));
    if (!buffer.validate(effect != nullptr)) {
        return nullptr;
    }

    
    sk_sp<SkData> uniforms = buffer.readByteArrayAsData();
    if (!buffer.validate(uniforms->size() == effect->uniformSize())) {
        return nullptr;
    }

    
    STArray<4, std::string_view> childShaderNames;
    STArray<4, SkString> childShaderNameStrings;
    childShaderNames.resize(common.inputCount());
    childShaderNameStrings.resize(common.inputCount());
    for (int i = 0; i < common.inputCount(); i++) {
        buffer.readString(&childShaderNameStrings[i]);
        childShaderNames[i] = childShaderNameStrings[i].c_str();
    }

    SkRuntimeShaderBuilder builder(std::move(effect), std::move(uniforms));

    
    for (const SkRuntimeEffect::Child& child : builder.effect()->children()) {
        std::string_view name = child.name;
        switch (child.type) {
            case SkRuntimeEffect::ChildType::kBlender: {
                builder.child(name) = buffer.readBlender();
                break;
            }
            case SkRuntimeEffect::ChildType::kColorFilter: {
                builder.child(name) = buffer.readColorFilter();
                break;
            }
            case SkRuntimeEffect::ChildType::kShader: {
                builder.child(name) = buffer.readShader();
                break;
            }
        }
    }

    float maxSampleRadius = 0.f; 
    if (!buffer.isVersionLT(SkPicturePriv::kRuntimeImageFilterSampleRadius)) {
        maxSampleRadius = buffer.readScalar();
    }

    bool restrictOutputToInputBounds = false; 
    if (!buffer.isVersionLT(SkPicturePriv::kRuntimeImageFilterRestrictedOutput)) {
        restrictOutputToInputBounds = buffer.readBool();
    }

    if (!buffer.isValid()) {
        return nullptr;
    }

    return SkImageFilters::RuntimeShader(
            builder,
            maxSampleRadius,
            childShaderNames,
            
            SK_UNSAFE_TODO(
                    SkSpan<const sk_sp<SkImageFilter>>(common.inputs(), common.inputCount())),
            restrictOutputToInputBounds);
}

void SkRuntimeImageFilter::flatten(SkWriteBuffer& buffer) const {
    this->SkImageFilter_Base::flatten(buffer);
    fRuntimeEffectLock.acquire();
    buffer.writeString(fRuntimeEffectBuilder.effect()->source().c_str());
    buffer.writeDataAsByteArray(fRuntimeEffectBuilder.uniforms().get());
    for (const SkString& name : fChildShaderNames) {
        buffer.writeString(name.c_str());
    }
    for (size_t x = 0; x < fRuntimeEffectBuilder.children().size(); x++) {
        buffer.writeFlattenable(fRuntimeEffectBuilder.children()[x].flattenable());
    }
    fRuntimeEffectLock.release();

    buffer.writeScalar(fMaxSampleRadius);
    buffer.writeBool(fRestrictOutputToInputBounds);
}



skif::FilterResult SkRuntimeImageFilter::onFilterImage(const skif::Context& ctx) const {
    using ShaderFlags = skif::FilterResult::ShaderFlags;

    const int inputCount = this->countInputs();
    SkASSERT(inputCount == fChildShaderNames.size());

    skif::Context inputCtx = ctx.withNewDesiredOutput(
            this->applyMaxSampleRadius(ctx.mapping(), ctx.desiredOutput()));
    skif::FilterResult::Builder builder{ctx};
    skif::LayerSpace<SkIRect> actualInputBounds = skif::LayerSpace<SkIRect>::Empty();
    for (int i = 0; i < inputCount; ++i) {
        
        
        
        skif::FilterResult childOutput = this->getChildOutput(i, inputCtx);
        actualInputBounds.join(childOutput.layerBounds());
        builder.add(std::move(childOutput),
                    inputCtx.desiredOutput(),
                    ShaderFlags::kNonTrivialSampling);
    }

    std::optional<skif::LayerSpace<SkIRect>> explicitOutput;
    if (fRestrictOutputToInputBounds) {
        explicitOutput = this->applyMaxSampleRadius(ctx.mapping(), actualInputBounds);
    }

    return builder.eval([&](SkSpan<sk_sp<SkShader>> inputs) {
        
        
        fRuntimeEffectLock.acquire();
        for (int i = 0; i < inputCount; i++) {
            fRuntimeEffectBuilder.child(fChildShaderNames[i].c_str()) = inputs[i];
        }
        sk_sp<SkShader> shader = fRuntimeEffectBuilder.makeShader();

        
        
        for (int i = 0; i < inputCount; i++) {
            fRuntimeEffectBuilder.child(fChildShaderNames[i].c_str()) = nullptr;
        }
        fRuntimeEffectLock.release();

        return shader;
    }, explicitOutput, true);
}

skif::LayerSpace<SkIRect> SkRuntimeImageFilter::onGetInputLayerBounds(
        const skif::Mapping& mapping,
        const skif::LayerSpace<SkIRect>& desiredOutput,
        std::optional<skif::LayerSpace<SkIRect>> contentBounds) const {
    const int inputCount = this->countInputs();
    if (inputCount <= 0) {
        return skif::LayerSpace<SkIRect>::Empty();
    } else {
        
        skif::LayerSpace<SkIRect> requiredInput =
                this->applyMaxSampleRadius(mapping, desiredOutput);

        
        return skif::LayerSpace<SkIRect>::Union(
                inputCount,
                [&](int i) {
                    return this->getChildInputLayerBounds(i, mapping, requiredInput, contentBounds);
                });
    }
}

std::optional<skif::LayerSpace<SkIRect>> SkRuntimeImageFilter::onGetOutputLayerBounds(
        const skif::Mapping& mapping,
        std::optional<skif::LayerSpace<SkIRect>> contentBounds) const {
    if (fRestrictOutputToInputBounds) {
        const int inputCount = this->countInputs();
        bool childIsUnbounded = false;
        auto childOutput = skif::LayerSpace<SkIRect>::Union(
                inputCount,
                [&](int i) {
                    auto o = this->getChildOutputLayerBounds(i, mapping, contentBounds);
                    if (o) {
                        return *o;
                    } else {
                        childIsUnbounded = true;
                        
                        return skif::LayerSpace<SkIRect>::Empty();
                    }
                });
        if (!childIsUnbounded) {
            return this->applyMaxSampleRadius(mapping, childOutput);
        }
    }
    
    return skif::LayerSpace<SkIRect>::Unbounded();
}

SkRect SkRuntimeImageFilter::computeFastBounds(const SkRect& src) const {
    if (fRestrictOutputToInputBounds) {
        SkRect bounds = this->SkImageFilter::computeFastBounds(src);
        bounds.outset(fMaxSampleRadius, fMaxSampleRadius);
        return bounds;
    }
    
    return SkRectPriv::MakeLargeS32();
}
