



"use strict";







if (!navigator.connection) {
  const connection = Object.freeze({
    downlink: 10,
    effectiveType: "4g",
    rtt: 50,
    saveData: false,
    addEventListener() {},
    removeEventListener() {},
    dispatchEvent() {
      return true;
    },
  });
  Object.defineProperty(Navigator.prototype, "connection", {
    configurable: true,
    enumerable: true,
    get() {
      return connection;
    },
  });
  window.__webcompat = (window.__webcompat ?? new Set()).add(
    "navigator.connection"
  );
}
