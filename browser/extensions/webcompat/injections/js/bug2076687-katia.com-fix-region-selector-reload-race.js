



"use strict";












document.addEventListener(
  "click",
  e => {
    const link = e.target?.closest?.('a[onclick*="SelectPais_2"]');
    if (link && !link.getAttribute("href")) {
      e.preventDefault();
      console.info(
        "Region selector link navigation has been prevented for compatibility reasons. See https://bugzil.la/2076687 for details."
      );
    }
  },
  true
);
