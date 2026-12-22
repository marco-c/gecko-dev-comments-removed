



"use strict";


const {
  createFactory,
  PureComponent,
} = require("resource://devtools/client/shared/vendor/react.mjs");
const PropTypes = require("resource://devtools/client/shared/vendor/react-prop-types.mjs");

const {
  L10N,
} = require("resource://devtools/client/accessibility/utils/l10n.js");

const {
  accessibility: {
    SCORES: { BEST_PRACTICES, FAIL, WARNING },
  },
} = require("resource://devtools/shared/constants.js");

loader.lazyGetter(this, "Badge", () =>
  createFactory(
    require("resource://devtools/client/accessibility/components/Badge.js")
  )
);





class KeyboardBadge extends PureComponent {
  static get propTypes() {
    return {
      error: PropTypes.string,
      score: PropTypes.string,
    };
  }

  render() {
    const { error, score } = this.props;
    if (error || ![BEST_PRACTICES, FAIL, WARNING].includes(score)) {
      return null;
    }

    const { value, attributes } = L10N.getMessage(
      "accessibility-badge-keyboard"
    );
    return Badge({
      score,
      label: value,
      tooltip: attributes.title,
    });
  }
}

module.exports = KeyboardBadge;
