


"use strict";





const PAGE =
  getRootDirectory(gTestPath).replace(
    "chrome://mochitests/content",
    "https://example.com"
  ) + "file_vt_same_doc_scroll_anchoring.html";

add_setup(async function () {
  await SpecialPowers.pushPrefEnv({
    set: [["layout.css.scroll-anchoring.enabled", true]],
  });
});

add_task(async function test_scroll_position_after_same_doc_vt() {
  await BrowserTestUtils.withNewTab({ gBrowser, url: PAGE }, async browser => {
    const result = await SpecialPowers.spawn(browser, [], async () => {
      const win = content;
      const paintAndFlushApz = async () => {
        await new Promise(r =>
          win.requestAnimationFrame(() => win.requestAnimationFrame(r))
        );
        await new Promise(resolve => {
          const onFlushed = () => {
            Services.obs.removeObserver(onFlushed, "apz-repaints-flushed");
            resolve();
          };
          Services.obs.addObserver(onFlushed, "apz-repaints-flushed");
          if (!win.windowUtils.flushApzRepaints()) {
            onFlushed();
          }
        });
      };

      win.scrollTo(0, 1000);
      await paintAndFlushApz();
      await win.wrappedJSObject.runTransition();
      await paintAndFlushApz();
      return {
        targetTop: win.document.getElementById("target").getBoundingClientRect()
          .top,
        scrollY: win.scrollY,
        visualTop: win.visualViewport.pageTop,
      };
    });

    info(JSON.stringify(result));
    Assert.lessOrEqual(
      Math.abs(result.targetTop),
      5,
      "The scrolled-to element is at the top of the viewport"
    );
    Assert.lessOrEqual(
      Math.abs(result.scrollY - result.visualTop),
      1,
      "The layout and visual scroll positions are the same"
    );
  });
});
