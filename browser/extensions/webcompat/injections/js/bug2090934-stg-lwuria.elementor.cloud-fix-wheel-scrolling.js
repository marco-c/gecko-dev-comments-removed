



"use strict";










{
  const { addEventListener } = window;
  window.addEventListener = function (type, listener, options) {
    if (
      type === "DOMMouseScroll" &&
      listener &&
      listener === window.smooth_scroll_listener
    ) {
      console.info(
        "The site's smooth scrolling has been disabled for compatibility reasons. See https://bugzil.la/2090934 for details."
      );
      return undefined;
    }
    return addEventListener.call(this, type, listener, options);
  };
}
