



"use strict";












if (!window.__firefoxWebCompatFixBug2106503) {
  Object.defineProperty(window, "__firefoxWebCompatFixBug2106503", {
    configurable: false,
    value: true,
  });

  let logged = false;
  window.addEventListener(
    "error",
    e => {
      const { target } = e;
      if (
        !e.isTrusted ||
        !(target instanceof HTMLLinkElement) ||
        target.relList?.contains("preload") !== true ||
        target.as !== "script"
      ) {
        return;
      }
      e.stopImmediatePropagation();
      if (!logged) {
        logged = true;
        console.info(
          "Script preload error events have been suppressed for compatibility reasons. See https://bugzil.la/2106503 for details."
        );
      }
    },
    true
  );
}
