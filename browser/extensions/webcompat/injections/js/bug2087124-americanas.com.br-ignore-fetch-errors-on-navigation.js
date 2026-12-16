



"use strict";













if (!window.__firefoxWebCompatFixBug2087124) {
  Object.defineProperty(window, "__firefoxWebCompatFixBug2087124", {
    configurable: false,
    value: true,
  });

  let navigatingAway = false;
  window.addEventListener("beforeunload", () => {
    navigatingAway = true;
  });

  const { fetch } = window;
  window.fetch = function () {
    return fetch.apply(this, arguments).catch(err => {
      if (navigatingAway && err?.name === "TypeError") {
        console.info(
          "A fetch failure during navigation has been ignored for compatibility reasons. See https://bugzil.la/2087124 for details."
        );
        return new Promise(() => {});
      }
      throw err;
    });
  };
}
