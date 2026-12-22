


"use strict";


const {
  createFactory,
} = require("resource://devtools/client/shared/vendor/react.mjs");
const {
  div,
  p,
  img,
} = require("resource://devtools/client/shared/vendor/react-dom-factories.js");
const FluentReact = require("resource://devtools/client/shared/vendor/fluent-react.js");
const Localized = createFactory(FluentReact.Localized);
const MDNLink = createFactory(
  require("resource://devtools/client/shared/components/MdnLink.js")
);


const {
  L10N,
} = require("resource://devtools/client/accessibility/utils/l10n.js");

const {
  A11Y_LEARN_MORE_LINK,
} = require("resource://devtools/client/accessibility/constants.js");





function Description() {
  return div(
    { className: "description", role: "presentation", tabIndex: "-1" },
    div(
      { className: "general", role: "presentation", tabIndex: "-1" },
      img({
        src: "chrome://devtools/skin/images/accessibility.svg",
        alt: L10N.getAttributes("accessibility-logo").alt,
      }),
      div(
        { role: "presentation", tabIndex: "-1" },
        Localized(
          {
            id: "accessibility-description-general",
            a: MDNLink({ url: A11Y_LEARN_MORE_LINK }),
          },
          p({})
        ),
        p({}, L10N.getStr("accessibility-enable-disabled-by-pref"))
      )
    )
  );
}


exports.Description = Description;
