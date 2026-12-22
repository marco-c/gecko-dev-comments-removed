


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
  accessibility: { SCORES },
} = require("resource://devtools/shared/constants.js");

loader.lazyGetter(this, "Badge", () =>
  createFactory(
    require("resource://devtools/client/accessibility/components/Badge.js")
  )
);






class ContrastBadge extends PureComponent {
  static get propTypes() {
    return {
      error: PropTypes.string,
      score: PropTypes.string,
    };
  }

  render() {
    const { error, score } = this.props;
    if (error || score !== SCORES.FAIL) {
      return null;
    }

    const { value, attributes } = L10N.getMessage(
      "accessibility-badge-contrast"
    );
    return Badge({
      score,
      label: value,
      ariaLabel: attributes["aria-label"],
      tooltip: attributes.title,
    });
  }
}

module.exports = ContrastBadge;
