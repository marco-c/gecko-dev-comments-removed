



"use strict";

const { ColorPickerCommon } = ChromeUtils.importESModule(
  "chrome://global/content/bindings/colorpicker-common.mjs"
);

const EventEmitter = require("resource://devtools/shared/event-emitter.js");

loader.lazyRequireGetter(
  this,
  ["getTextProperties", "getContrastRatioAgainstBackground"],
  "resource://devtools/shared/accessibility.js",
  true
);
loader.lazyGetter(this, "ColorPickerBundle", () => {
  return new Localization(["devtools/client/colorpicker.ftl"], true);
});
const XHTML_NS = "http://www.w3.org/1999/xhtml";
const CONTRAST_TOOLTIP_IDS = {
  AA: "colorpicker-tooltip-contrast-aa",
  AAA: "colorpicker-tooltip-contrast-aaa",
  FAIL: "colorpicker-tooltip-contrast-fail",
};
























class Spectrum extends ColorPickerCommon {
  constructor(parentEl, rgb) {
    const element = parentEl.ownerDocument.createElement("div");
    
    element.innerHTML = `
    <section class="spectrum-color-picker">
      <div class="spectrum-color spectrum-box"
           tabindex="0"
           role="slider"
           aria-describedby="spectrum-dragger">
        <div class="spectrum-sat">
          <div class="spectrum-val">
            <div class="spectrum-dragger" id="spectrum-dragger"></div>
          </div>
        </div>
      </div>
    </section>
    <section class="spectrum-controls">
      <div class="spectrum-color-preview"></div>
      <div class="spectrum-slider-container">
        <div class="spectrum-hue spectrum-box"></div>
        <div class="spectrum-alpha spectrum-checker spectrum-box"></div>
      </div>
    </section>
    <section class="spectrum-color-contrast accessibility-color-contrast">
      <div class="contrast-ratio-header-and-single-ratio">
        <span class="contrast-ratio-label" role="presentation"></span>
        <span class="contrast-value-and-swatch contrast-ratio-single" role="presentation">
          <span class="accessibility-contrast-value"></span>
        </span>
      </div>
      <div class="contrast-ratio-range">
        <span class="contrast-value-and-swatch contrast-ratio-min" role="presentation">
          <span class="accessibility-contrast-value"></span>
        </span>
        <span class="accessibility-color-contrast-separator"></span>
        <span class="contrast-value-and-swatch contrast-ratio-max" role="presentation">
          <span class="accessibility-contrast-value"></span>
        </span>
      </div>
    </section>
  `;
    super(element);
    EventEmitter.decorate(this);

    parentEl.appendChild(this.element);

    
    const eyedropper = this.document.createElementNS(XHTML_NS, "button");
    eyedropper.id = "eyedropper-button";
    eyedropper.className = "devtools-button";
    eyedropper.style.pointerEvents = "auto";
    eyedropper.setAttribute(
      "aria-label",
      ColorPickerBundle.formatValueSync("colorpicker-tooltip-eyedropper-title")
    );
    this.controls.insertBefore(eyedropper, this.colorPreview);

    
    this.spectrumContrast = this.element.querySelector(
      ".spectrum-color-contrast"
    );
    this.contrastLabel = this.element.querySelector(".contrast-ratio-label");
    [this.contrastValue, this.contrastValueMin, this.contrastValueMax] =
      this.element.querySelectorAll(".accessibility-contrast-value");

    
    const learnMore = this.document.createElementNS(XHTML_NS, "a");
    learnMore.className = "learn-more-link mdn-link";
    learnMore.textContent = ColorPickerBundle.formatValueSync(
      "colorpicker-tooltip-contrast-learn-more"
    );
    this.element
      .querySelector(".contrast-ratio-header-and-single-ratio")
      .appendChild(learnMore);
    this.element
      .querySelector(".contrast-ratio-range")
      .appendChild(learnMore.cloneNode(true));

    if (rgb) {
      this.rgb = rgb;
      this.updateUI();
    }
  }

  set textProps(style) {
    this._textProps = style
      ? {
          fontSize: style["font-size"].value,
          fontWeight: style["font-weight"].value,
          opacity: style.opacity.value,
        }
      : null;
  }

  set backgroundColorData(colorData) {
    this._backgroundColorData = colorData;
  }

  get backgroundColorData() {
    return this._backgroundColorData;
  }

  get textProps() {
    return this._textProps;
  }

  onChange() {
    this.emit("changed", this.rgb, this.rgbCssString);
  }

  






  updateContrastLabel(isLargeText) {
    if (!isLargeText) {
      this.contrastLabel.textContent = ColorPickerBundle.formatValueSync(
        "colorpicker-tooltip-contrast-label"
      );
      return;
    }

    const [largeText] = ColorPickerBundle.formatMessagesSync([
      { id: "colorpicker-tooltip-contrast-large-text" },
    ]);
    const contrastLabelStr = ColorPickerBundle.formatValueSync(
      "colorpicker-tooltip-contrast-label-large-text",
      { largeText: largeText.value }
    );

    
    const contents = contrastLabelStr
      .split(largeText.value, 2)
      .map(content => this.document.createTextNode(content));
    const largeTextIndicator = this.document.createElementNS(XHTML_NS, "span");
    largeTextIndicator.className = "accessibility-color-contrast-large-text";
    largeTextIndicator.textContent = largeText.value;
    largeTextIndicator.title =
      largeText.attributes.find(({ name }) => name === "title")?.value ?? "";
    contents.splice(1, 0, largeTextIndicator);

    
    this.contrastLabel.replaceChildren(...contents);
  }

  











  updateContrastValueEl(el, score, value, backgroundColor) {
    el.classList.toggle(score, true);
    el.textContent = value.toFixed(2);
    const titleId = CONTRAST_TOOLTIP_IDS[score];
    if (titleId) {
      el.title = ColorPickerBundle.formatValueSync(titleId, {
        backgroundColor: `rgba(${backgroundColor})`,
      });
    } else {
      console.error(`Unexpected contrast score: ${score}`);
      el.title = "";
    }
    el.parentElement.style.setProperty(
      "--accessibility-contrast-color",
      this.rgbCssString
    );
    el.parentElement.style.setProperty(
      "--accessibility-contrast-bg",
      `rgba(${backgroundColor})`
    );
  }

  










  updateContrast() {
    
    this.spectrumContrast.classList.toggle("visible", false);
    this.spectrumContrast.classList.toggle("range", false);
    this.spectrumContrast.classList.toggle("error", false);
    
    this.contrastValue.className =
      this.contrastValueMin.className =
      this.contrastValueMax.className =
        "accessibility-contrast-value";

    if (!this.contrastEnabled) {
      return;
    }

    const isRange = this.backgroundColorData.min !== undefined;
    this.spectrumContrast.classList.toggle("visible", true);
    this.spectrumContrast.classList.toggle("range", isRange);

    const colorContrast = getContrastRatio(
      {
        ...this.textProps,
        color: this.rgbCssString,
      },
      this.backgroundColorData
    );

    const {
      value,
      min,
      max,
      score,
      scoreMin,
      scoreMax,
      backgroundColor,
      backgroundColorMin,
      backgroundColorMax,
      isLargeText,
      error,
    } = colorContrast;

    if (error) {
      this.updateContrastLabel(false);
      this.spectrumContrast.classList.toggle("error", true);

      
      
      const contrastValEl = isRange
        ? this.contrastValueMin
        : this.contrastValue;
      const [contrastError] = ColorPickerBundle.formatMessagesSync([
        { id: "colorpicker-tooltip-contrast-error" },
      ]);
      contrastValEl.textContent = contrastError.value;
      contrastValEl.title =
        contrastError.attributes.find(({ name }) => name === "title")?.value ??
        "";

      return;
    }

    this.updateContrastLabel(isLargeText);
    if (!isRange) {
      this.updateContrastValueEl(
        this.contrastValue,
        score,
        value,
        backgroundColor
      );

      return;
    }

    this.updateContrastValueEl(
      this.contrastValueMin,
      scoreMin,
      min,
      backgroundColorMin
    );
    this.updateContrastValueEl(
      this.contrastValueMax,
      scoreMax,
      max,
      backgroundColorMax
    );
  }

  updateUI() {
    super.updateUI();
    this.updateContrast();
  }

  destroy() {
    super.destroy();
    this.spectrumContrast = null;
    this.contrastValue = this.contrastValueMin = this.contrastValueMax = null;
    this.contrastLabel = null;
  }
}













function getContrastRatio(computedStyle, backgroundColor) {
  const props = getTextProperties(computedStyle);

  if (!props) {
    return {
      error: true,
    };
  }

  return getContrastRatioAgainstBackground(backgroundColor, props);
}

module.exports = Spectrum;
