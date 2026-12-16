


"use strict";

const TEST_ROOT = getRootDirectory(gTestPath).replace(
  "chrome://mochitests/content/",
  "https://example.com/"
);
const TEST_PAGE = TEST_ROOT + "get_user_media.html";


const SHOWS_INDICATOR = !Services.appinfo.isWayland;

add_setup(async function () {
  await SpecialPowers.pushPrefEnv({
    set: [
      [PREF_PERMISSION_FAKE, true],
      [PREF_AUDIO_LOOPBACK, ""],
      [PREF_VIDEO_LOOPBACK, ""],
      [PREF_FAKE_STREAMS, true],
      [PREF_FOCUS_SOURCE, false],
    ],
  });
});







function markSharedThroughOsPicker(aMediaSource) {
  const { WebRTCParent } = ChromeUtils.importESModule(
    "resource:///actors/WebRTCParent.sys.mjs"
  );
  const { receiveMessage } = WebRTCParent.prototype;
  const restore = () => {
    WebRTCParent.prototype.receiveMessage = receiveMessage;
  };
  registerCleanupFunction(restore);
  WebRTCParent.prototype.receiveMessage = function (aMessage) {
    if (aMessage.name == "webrtc:UpdateIndicators") {
      for (const device of aMessage.data.devices ?? []) {
        if (device.mediaSource == aMediaSource) {
          device.canRequestOsLevelPrompt = true;
        }
      }
    }
    return receiveMessage.call(this, aMessage);
  };
  return restore;
}

async function checkIndicatorVisible(aIndicator, aExpected, aMessage) {
  const docElt = aIndicator.document.documentElement;
  await TestUtils.waitForCondition(
    () => docElt.getAttribute("visible") == String(aExpected),
    aMessage
  );
  is(docElt.getAttribute("visible"), String(aExpected), aMessage);
}





add_task(async function testOsPickerHidesFloatingIndicator() {
  const restore = markSharedThroughOsPicker("screen");
  try {
    let indicatorClosedPromise;
    await BrowserTestUtils.withNewTab(TEST_PAGE, async browser => {
      let indicatorPromise = promiseIndicatorWindow();
      await shareDevices(browser, false, false, SHARE_SCREEN);
      let indicator = await indicatorPromise;

      await checkIndicatorVisible(
        indicator,
        SHOWS_INDICATOR && !IS_MAC,
        "Floating indicator is hidden on macOS"
      );

      indicatorClosedPromise = BrowserTestUtils.domWindowClosed(indicator);
    });
    
    await indicatorClosedPromise;
  } finally {
    restore();
  }
});





add_task(async function testMixedSharingShowsFloatingIndicator() {
  const restore = markSharedThroughOsPicker("screen");
  try {
    let indicatorClosedPromise;
    await BrowserTestUtils.withNewTab(TEST_PAGE, async browser => {
      let indicatorPromise = promiseIndicatorWindow();
      await shareDevices(browser, false, false, SHARE_SCREEN);
      let indicator = await indicatorPromise;

      await checkIndicatorVisible(
        indicator,
        SHOWS_INDICATOR && !IS_MAC,
        "Floating indicator is hidden on macOS with only the OS picker"
      );

      await shareDevices(browser, false, false, SHARE_WINDOW);

      await checkIndicatorVisible(
        indicator,
        SHOWS_INDICATOR,
        "Floating indicator is shown once a window is shared without it"
      );

      indicatorClosedPromise = BrowserTestUtils.domWindowClosed(indicator);
    });
    
    await indicatorClosedPromise;
  } finally {
    restore();
  }
});
