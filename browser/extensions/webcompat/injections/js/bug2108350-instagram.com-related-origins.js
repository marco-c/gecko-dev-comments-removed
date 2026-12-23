



"use strict";











if (!window.__firefoxWebCompatFixBug2108350) {
  Object.defineProperty(window, "__firefoxWebCompatFixBug2108350", {
    configurable: false,
    value: true,
  });

  const wrapFactory = factory => {
    const wrapped = function (...args) {
      const result = factory.apply(this, args);
      for (const arg of args) {
        if (typeof arg?.isRelatedOriginSupported === "function") {
          arg.isRelatedOriginSupported = () => true;
          console.info(
            "Instagram's passkey support check has been altered for compatibility reasons. See https://bugzil.la/2108350 for details."
          );
        }
      }
      return result;
    };
    
    Object.defineProperty(wrapped, "length", { value: factory.length });
    return wrapped;
  };

  let define;
  Object.defineProperty(window, "__d", {
    configurable: true,
    get() {
      return define;
    },
    set(original) {
      if (typeof original !== "function") {
        define = original;
        return;
      }
      define = function (name, deps, factory, ...rest) {
        if (name === "CAAPasskeyUtils" && typeof factory === "function") {
          factory = wrapFactory(factory);
        }
        return original.call(this, name, deps, factory, ...rest);
      };
    },
  });
}
