



"use strict";












if (!window.__firefoxWebCompatFixBug2054315) {
  Object.defineProperty(window, "__firefoxWebCompatFixBug2054315", {
    configurable: false,
    value: true,
  });

  console.info(
    "Extra resize events are dispatched while in fullscreen for compatibility reasons. See https://bugzil.la/2054315 for details."
  );

  let observer;
  document.addEventListener("fullscreenchange", () => {
    observer?.disconnect();
    observer = undefined;
    const player =
      document.fullscreenElement && document.querySelector("#movie_player");
    if (player) {
      observer = new ResizeObserver(() =>
        window.dispatchEvent(new Event("resize"))
      );
      observer.observe(player);
    }
  });
}
