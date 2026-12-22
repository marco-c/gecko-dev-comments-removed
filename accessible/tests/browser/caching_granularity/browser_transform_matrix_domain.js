



"use strict";


addAccessibleTask(
  `<div id="test" style="transform:translate(100px, 100px);"></div>`,
  async function (browser, docAcc) {
    let acc = findAccessibleChildByID(docAcc, "test");
    await testAttributeCachePresence(acc, "transform", () => {
      acc.getBounds({}, {}, {}, {});
    });
  },
  {
    topLevel: true,
    iframe: true,
    remoteIframe: true,
    cacheDomains: CacheDomain.None,
  }
);


addAccessibleTask(
  `<svg id="test" width="200" height="200" viewBox="0 0 100 100"></svg>`,
  async function testViewBoxTransform(browser, docAcc) {
    let acc = findAccessibleChildByID(docAcc, "test");
    await testAttributeCachePresence(acc, "viewBox", () => {
      acc.getBounds({}, {}, {}, {});
    });
  },
  {
    topLevel: true,
    iframe: true,
    remoteIframe: true,
    cacheDomains: CacheDomain.None,
  }
);
