


"use strict";

const { NimbusTestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/NimbusTestUtils.sys.mjs"
);

const TEST_ROOT = getRootDirectory(gTestPath).replace(
  "chrome://mochitests/content/",
  "https://example.com/"
);
const TEST_PAGE = TEST_ROOT + "get_user_media.html";
const SHARED_TAB_TITLE = "Title of the shared tab";
const permissionError =
  "error: NotAllowedError: The request is not allowed " +
  "by the user agent or the platform in the current context.";








async function openPickerAndFindTab(aBrowser, aBrowserId) {
  let promise = promisePopupNotificationShown("webRTC-shareDevices");
  await promiseRequestDevice(false, true, null, "screen", aBrowser);
  await promise;
  checkDeviceSelectors(["screen"]);

  let menulist = document.getElementById("webRTC-selectWindow-menulist");
  for (let i = 0; i < menulist.itemCount; ++i) {
    let item = menulist.getItemAtIndex(i);
    if (item.mediaSource == "browser" && item.deviceId == String(aBrowserId)) {
      return item;
    }
  }
  return null;
}

async function denyPicker(aBrowser) {
  let observerPromise = expectObserverCalled("getUserMedia:response:deny");
  await promiseMessage(
    permissionError,
    () => activateSecondaryAction(kActionDeny),
    1,
    aBrowser
  );
  await observerPromise;
  SitePermissions.removeFromPrincipal(null, "screen", aBrowser);
}




add_task(async function testTabSharing() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;

  await openPickerAndFindTab(browser, browser.browserId);
  await denyPicker(browser);

  let sharedTab = BrowserTestUtils.addTab(
    gBrowser,
    `data:text/html,<title>${SHARED_TAB_TITLE}</title>`
  );
  await BrowserTestUtils.browserLoaded(sharedTab.linkedBrowser);
  await TestUtils.waitForCondition(
    () => sharedTab.linkedBrowser.contentTitle == SHARED_TAB_TITLE,
    "Waiting for the tab title"
  );

  let menuitem = await openPickerAndFindTab(
    browser,
    sharedTab.linkedBrowser.browserId
  );
  is(
    menuitem?.label,
    SHARED_TAB_TITLE,
    "The picker lists the new tab with its title"
  );
  if (!menuitem) {
    await denyPicker(browser);
    BrowserTestUtils.removeTab(sharedTab);
    await BrowserTestUtils.removeTab(tab);
    return;
  }

  menuitem.doCommand();
  let observerPromise1 = expectObserverCalled("getUserMedia:response:allow");
  let observerPromise2 = expectObserverCalled("recording-device-events");
  await promiseMessage(
    "ok",
    () => PopupNotifications.panel.firstElementChild.button.click(),
    1,
    browser
  );
  await observerPromise1;
  await observerPromise2;

  let label = await SpecialPowers.spawn(browser, [], () => {
    return content.wrappedJSObject.gStreams[0].getVideoTracks()[0].label;
  });
  is(label, "Tab", "The track label does not expose the tab title");

  let recordingEndedPromise = expectObserverCalled(
    "recording-window-ended",
    1,
    browser.browsingContext
  );
  await BrowserTestUtils.removeTab(tab);
  await recordingEndedPromise;
  BrowserTestUtils.removeTab(sharedTab);
});

async function addTabToShare() {
  let tab = BrowserTestUtils.addTab(
    gBrowser,
    `data:text/html,<title>${SHARED_TAB_TITLE}</title>`
  );
  await BrowserTestUtils.browserLoaded(tab.linkedBrowser);
  return tab;
}














async function shareTab(aBrowser, aSharedTab, aBeforeAllow) {
  let menuitem = await openPickerAndFindTab(
    aBrowser,
    aSharedTab.linkedBrowser.browserId
  );
  ok(menuitem, "The picker lists the tab to share");
  await aBeforeAllow?.();
  menuitem.doCommand();
  let observerPromise1 = expectObserverCalled("getUserMedia:response:allow");
  let observerPromise2 = expectObserverCalled("recording-device-events");
  await promiseMessage(
    "ok",
    () => PopupNotifications.panel.firstElementChild.button.click(),
    1,
    aBrowser
  );
  await observerPromise1;
  await observerPromise2;
}

async function waitForBeingShared(aTab, aShared) {
  return BrowserTestUtils.waitForMutationCondition(
    aTab,
    { attributes: true },
    () => aTab.hasAttribute("is-being-shared") == aShared,
    {
      msg: `Waiting for is-being-shared to be ${aShared ? "set" : "removed"}`,
    }
  );
}





add_task(async function testSharedTabAttribute() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  await shareTab(browser, sharedTab);
  await waitForBeingShared(sharedTab, true);
  ok(
    sharedTab.hasAttribute("is-being-shared"),
    "The shared tab is marked as being shared"
  );
  ok(
    !tab.hasAttribute("is-being-shared"),
    "The tab doing the sharing is not marked as being shared"
  );

  await closeStream(false, null, true);
  await waitForBeingShared(sharedTab, false);
  ok(
    !sharedTab.hasAttribute("is-being-shared"),
    "The shared tab is no longer marked once the stream is closed"
  );

  BrowserTestUtils.removeTab(sharedTab);
  BrowserTestUtils.removeTab(tab);
});




add_task(async function testSharedTabAttributeOnSharingTabClose() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  await shareTab(browser, sharedTab);
  await waitForBeingShared(sharedTab, true);

  let recordingEndedPromise = expectObserverCalled(
    "recording-window-ended",
    1,
    browser.browsingContext
  );
  BrowserTestUtils.removeTab(tab);
  await recordingEndedPromise;
  await waitForBeingShared(sharedTab, false);
  ok(
    !sharedTab.hasAttribute("is-being-shared"),
    "The shared tab is no longer marked once the sharing tab is closed"
  );

  BrowserTestUtils.removeTab(sharedTab);
});




add_task(async function testSharedTabAttributeOnSharedTabUnload() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  await shareTab(browser, sharedTab);
  await waitForBeingShared(sharedTab, true);

  ok(gBrowser.discardBrowser(sharedTab), "The shared tab was unloaded");
  ok(
    !sharedTab.hasAttribute("is-being-shared"),
    "The shared tab is no longer marked once it is unloaded"
  );

  await closeStream(false, null, true);
  ok(
    !sharedTab.hasAttribute("is-being-shared"),
    "The unloaded tab is still not marked once the stream is closed"
  );

  BrowserTestUtils.removeTab(sharedTab);
  BrowserTestUtils.removeTab(tab);
});





add_task(async function testSharedTabAttributeAfterTearOff() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  await shareTab(browser, sharedTab);
  await waitForBeingShared(sharedTab, true);

  let win = gBrowser.replaceTabWithWindow(sharedTab);
  await whenDelayedStartupFinished(win);
  let movedTab = win.gBrowser.selectedTab;
  ok(
    movedTab.hasAttribute("is-being-shared"),
    "The torn off tab is still marked as being shared"
  );

  await closeStream(
    false,
    null,
    true,
    browser.browsingContext,
    browser.browsingContext
  );
  await waitForBeingShared(movedTab, false);
  ok(
    !movedTab.hasAttribute("is-being-shared"),
    "The torn off tab is no longer marked once the stream is closed"
  );

  await BrowserTestUtils.closeWindow(win);
  BrowserTestUtils.removeTab(tab);
});





add_task(async function testNoSharedTabAttributeForCamera() {
  await SpecialPowers.pushPrefEnv({
    set: [
      [PREF_PERMISSION_FAKE, true],
      [PREF_AUDIO_LOOPBACK, ""],
      [PREF_VIDEO_LOOPBACK, ""],
      [PREF_FAKE_STREAMS, true],
      [PREF_FOCUS_SOURCE, false],
    ],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;

  let promise = promisePopupNotificationShown("webRTC-shareDevices");
  let observerPromise = expectObserverCalled("getUserMedia:request");
  await promiseRequestDevice(true, true, null, null, browser);
  await promise;
  await observerPromise;
  checkDeviceSelectors(["microphone", "camera"]);

  let observerPromise1 = expectObserverCalled("getUserMedia:response:allow");
  let observerPromise2 = expectObserverCalled("recording-device-events");
  await promiseMessage(
    "ok",
    () => PopupNotifications.panel.firstElementChild.button.click(),
    1,
    browser
  );
  await observerPromise1;
  await observerPromise2;
  await checkSharingUI({ audio: true, video: true });

  ok(
    !gBrowser.tabs.some(t => t.hasAttribute("is-being-shared")),
    "No tab is marked as being shared"
  );

  await closeStream(false, null, true);
  BrowserTestUtils.removeTab(tab);
});





add_task(async function testSharingIndicatorWithFeatureDisabled() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  await shareTab(browser, sharedTab);
  await waitForBeingShared(sharedTab, true);
  is(
    tab.getAttribute("sharing"),
    "screen",
    "The tab doing the sharing has the sharing indicator"
  );
  ok(
    !sharedTab.hasAttribute("sharing"),
    "The shared tab has no sharing indicator"
  );
  is(
    getComputedStyle(sharedTab.sharingIcon).display,
    "none",
    "The sharing icon of the shared tab is hidden"
  );

  await closeStream(false, null, true);
  await waitForBeingShared(sharedTab, false);
  ok(!tab.hasAttribute("sharing"), "The sharing indicator is gone");

  BrowserTestUtils.removeTab(sharedTab);
  BrowserTestUtils.removeTab(tab);
});






add_task(async function testSharingIndicatorOnSharedTab() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  let doExperimentCleanup;
  await shareTab(browser, sharedTab, async () => {
    doExperimentCleanup = await NimbusTestUtils.enrollWithFeatureConfig({
      featureId: "screenSharing",
      value: { enabled: true },
    });
  });
  await waitForBeingShared(sharedTab, true);
  is(
    sharedTab.getAttribute("sharing"),
    "tab",
    "The shared tab has the sharing indicator"
  );
  ok(
    !tab.hasAttribute("sharing"),
    "The tab doing the sharing has no sharing indicator"
  );
  isnot(
    getComputedStyle(sharedTab.sharingIcon).display,
    "none",
    "The sharing icon of the shared tab is shown"
  );
  is(
    browser.sharingState.webRTC.screen,
    "Browser",
    "The tab doing the sharing is still known to share a tab"
  );

  await closeStream(false, null, true);
  await waitForBeingShared(sharedTab, false);
  ok(
    !sharedTab.hasAttribute("sharing"),
    "The shared tab has no sharing indicator once the stream is closed"
  );
  ok(
    !tab.hasAttribute("sharing"),
    "The tab doing the sharing still has no sharing indicator"
  );

  BrowserTestUtils.removeTab(sharedTab);
  BrowserTestUtils.removeTab(tab);
  await doExperimentCleanup();
});





add_task(async function testSharingIndicatorAfterTearOff() {
  await SpecialPowers.pushPrefEnv({
    set: [["media.getusermedia.browser.enabled", true]],
  });
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, TEST_PAGE);
  let browser = tab.linkedBrowser;
  let sharedTab = await addTabToShare();

  let doExperimentCleanup;
  await shareTab(browser, sharedTab, async () => {
    doExperimentCleanup = await NimbusTestUtils.enrollWithFeatureConfig({
      featureId: "screenSharing",
      value: { enabled: true },
    });
  });
  await waitForBeingShared(sharedTab, true);

  let win = gBrowser.replaceTabWithWindow(sharedTab);
  await whenDelayedStartupFinished(win);
  let movedTab = win.gBrowser.selectedTab;
  is(
    movedTab.getAttribute("sharing"),
    "tab",
    "The torn off tab still has the sharing indicator"
  );

  await closeStream(
    false,
    null,
    true,
    browser.browsingContext,
    browser.browsingContext
  );
  await waitForBeingShared(movedTab, false);
  ok(
    !movedTab.hasAttribute("sharing"),
    "The torn off tab has no sharing indicator once the stream is closed"
  );

  await BrowserTestUtils.closeWindow(win);
  BrowserTestUtils.removeTab(tab);
  await doExperimentCleanup();
});
