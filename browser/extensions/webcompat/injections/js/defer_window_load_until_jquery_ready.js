



"use strict";

if (document.readyState != "loaded") {
  let deferred = false;
  window.__webcompat = (window.__webcompat ?? new Set()).add(
    "window.load deferred until jQuery is ready"
  );
  window.addEventListener(
    "load",
    e => {
      if (deferred || !e.isTrusted || e.target !== document || !window.jQuery) {
        return;
      }
      deferred = true;
      e.stopImmediatePropagation();
      window.jQuery(() => {
        window.dispatchEvent(new Event("load"));
      });
    },
    true
  );
}
