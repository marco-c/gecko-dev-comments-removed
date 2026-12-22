



"use strict";













{
  const ENABLED_MESSAGE =
    "Event.stopPropagation() has been altered for message events on window for compatibility reasons. See https://bugzil.la/2086304 for details.";

  let logged = false;
  const noopStopPropagation = () => {
    if (!logged) {
      logged = true;
      console.info(ENABLED_MESSAGE);
    }
  };

  window.addEventListener(
    "message",
    e => {
      e.stopPropagation = noopStopPropagation;
    },
    true
  );
}
