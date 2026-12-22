



"use strict";

const {
  PureComponent,
} = require("resource://devtools/client/shared/vendor/react.mjs");
const dom = require("resource://devtools/client/shared/vendor/react-dom-factories.js");
const PropTypes = require("resource://devtools/client/shared/vendor/react-prop-types.mjs");





class OnboardingPage extends PureComponent {
  static get propTypes() {
    return {
      onAcceptButtonClick: PropTypes.func.isRequired,
    };
  }

  constructor() {
    super();

    this.state = {
      checkboxValue: true,
    };
  }

  onAccept = () => {
    
    
    if (!this.state.checkboxValue) {
      Services.prefs.setBoolPref("devtools.allow-about-toolbox-url", true);
    }

    this.props.onAcceptButtonClick();
  };

  onToggleCheckbox = () => {
    this.setState({ checkboxValue: !this.state.checkboxValue });
  };

  render() {
    return dom.article(
      {
        className: "onboarding-page qa-onboarding-page",
      },
      dom.div(
        { className: "onboarding-container" },
        dom.h1({ "data-l10n-id": "toolbox-onboarding-page-title" }),
        dom.p({ "data-l10n-id": "toolbox-onboarding-page-message" }),
        dom.p(
          {},
          dom.label(
            {},
            dom.input({
              type: "checkbox",
              checked: this.state.checkboxValue,
              onChange: this.onToggleCheckbox,
            }),
            dom.span({
              "data-l10n-id": "toolbox-onboarding-page-checkbox-label",
            })
          )
        ),
        dom.button({
          onClick: this.onAccept,
          autoFocus: true,
          "data-l10n-id": "toolbox-onboarding-page-accept-button",
        })
      )
    );
  }
}

module.exports = OnboardingPage;
