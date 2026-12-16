


"use strict";







add_setup(async function () {
  await SpecialPowers.pushPrefEnv({
    set: [["full-screen-api.ignore-widgets", true]],
  });
});

function getContentSize(browser) {
  return SpecialPowers.spawn(browser, [], () => ({
    width: content.innerWidth,
    height: content.innerHeight,
  }));
}

function getBrowserSize(browser) {
  let { width, height } = browser.getBoundingClientRect();
  return { width: Math.round(width), height: Math.round(height) };
}

async function resizeWindow(width, height) {
  if (window.outerWidth == width && window.outerHeight == height) {
    return;
  }
  let resized = BrowserTestUtils.waitForEvent(window, "resize");
  window.resizeTo(width, height);
  await resized;
}

add_task(async function test_content_gets_browser_size() {
  let { outerWidth, outerHeight } = window;
  let { availWidth, availHeight } = screen;
  
  
  await resizeWindow(availWidth - 200, availHeight - 200);
  registerCleanupFunction(() => resizeWindow(outerWidth, outerHeight));

  await BrowserTestUtils.withNewTab("https://example.com/", async browser => {
    
    
    let contentResized = BrowserTestUtils.waitForContentEvent(
      browser,
      "resize"
    );
    gNavToolbox.collapsed = true;
    document.documentElement.toggleAttribute(
      "fullscreenNavToolboxHidden",
      true
    );
    try {
      await contentResized;
      let before = getBrowserSize(browser);
      Assert.deepEqual(
        await getContentSize(browser),
        before,
        "Content has the browser's size before entering DOM fullscreen"
      );

      
      
      let chromeFullscreenChange = BrowserTestUtils.waitForEvent(
        document,
        "fullscreenchange"
      );
      await DOMFullscreenTestUtils.changeFullscreen(browser, true);
      await chromeFullscreenChange;
      await TestUtils.waitForTick();
      is(document.fullscreenElement, browser, "Entered DOM fullscreen");

      Assert.deepEqual(
        getBrowserSize(browser),
        before,
        "Browser size didn't change when entering DOM fullscreen"
      );
      Assert.deepEqual(
        await getContentSize(browser),
        before,
        "Content has the browser's size in DOM fullscreen"
      );

      await DOMFullscreenTestUtils.changeFullscreen(browser, false);
    } finally {
      gNavToolbox.collapsed = false;
      document.documentElement.removeAttribute("fullscreenNavToolboxHidden");
    }
  });
});
