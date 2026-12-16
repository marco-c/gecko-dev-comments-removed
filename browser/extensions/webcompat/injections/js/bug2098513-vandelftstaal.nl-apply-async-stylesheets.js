



"use strict";











window.addEventListener(
  "error",
  ({ target }) => {
    if (
      target?.localName === "link" &&
      target.rel === "preload" &&
      target.as === "style" &&
      target.hasAttribute("data-rocket-async")
    ) {
      target.rel = "stylesheet";
      console.info(
        "A failed stylesheet preload has been applied for compatibility reasons. See https://bugzil.la/2098513 for details."
      );
    }
  },
  true
);
