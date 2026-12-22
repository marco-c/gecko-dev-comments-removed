


"use strict";













async function scaleToDevicePixels(browser, cssWidth, cssHeight) {
  let devicePixelRatio = await getContentDevicePixelRatio(browser);
  return [
    Math.floor(Math.round(cssWidth) * devicePixelRatio),
    Math.floor(Math.round(cssHeight) * devicePixelRatio),
  ];
}





const SHORTCUT_VARIANTS = [
  { name: "lowercase", toKey: key => key, modifiers: { accelKey: true } },
  {
    name: "caps lock",
    toKey: key => key.toUpperCase(),
    modifiers: { accelKey: true, capsLockKey: true },
  },
];





function waitForDownloadFinished(publicDownloads) {
  return new Promise(resolve => {
    publicDownloads.addView({
      onDownloadChanged(download) {
        info("Download changed!");
        if (download.succeeded || download.error) {
          info("Download succeeded or errored");
          publicDownloads.removeView(this);
          resolve(download);
        }
      },
    });
  });
}

for (let variant of SHORTCUT_VARIANTS) {
  add_task(async function test_download_shortcut() {
    info(`Testing the download shortcut, ${variant.name}`);
    await testDownloadShortcut(variant.toKey("s"), variant.modifiers);
  });

  add_task(async function test_copy_shortcut() {
    info(`Testing the copy shortcut, ${variant.name}`);
    await testCopyShortcut(variant.toKey("c"), variant.modifiers);
  });
}

async function testDownloadShortcut(key, modifiers) {
  await SpecialPowers.pushPrefEnv({
    set: [["browser.download.useDownloadDir", true]],
  });

  let publicDownloads = await Downloads.getList(Downloads.PUBLIC);
  
  let downloadFinishedPromise = waitForDownloadFinished(publicDownloads);

  await BrowserTestUtils.withNewTab(
    {
      gBrowser,
      url: TEST_PAGE,
    },
    async browser => {
      let helper = new ScreenshotsHelper(browser);

      helper.triggerUIFromToolbar();
      await helper.waitForOverlay();
      await helper.dragOverlay(10, 10, 500, 500);

      let screenshotExit = TestUtils.topicObserved("screenshots-exit");

      
      
      await SimpleTest.promiseFocus(browser);
      EventUtils.synthesizeKey(key, modifiers);

      info("wait for download to finish");
      let download = await downloadFinishedPromise;

      ok(download.succeeded, "Download should succeed");

      await publicDownloads.removeFinished();
      await screenshotExit;

      helper.triggerUIFromToolbar();
      await helper.waitForOverlay();

      let screenshotReady = TestUtils.topicObserved(
        "screenshots-preview-ready"
      );

      let visibleButton = await helper.getPanelButton("#visible-page");
      visibleButton.click();

      await screenshotReady;

      screenshotExit = TestUtils.topicObserved("screenshots-exit");
      downloadFinishedPromise = waitForDownloadFinished(publicDownloads);

      EventUtils.synthesizeKey(key, modifiers);

      info("wait for download to finish");
      download = await downloadFinishedPromise;

      ok(download.succeeded, "Download should succeed");

      await publicDownloads.removeFinished();
      await screenshotExit;
    }
  );
}

async function testCopyShortcut(key, modifiers) {
  await BrowserTestUtils.withNewTab(
    {
      gBrowser,
      url: TEST_PAGE,
    },
    async browser => {
      let helper = new ScreenshotsHelper(browser);
      let contentInfo = await helper.getContentDimensions();
      ok(contentInfo, "Got dimensions back from the content");

      helper.triggerUIFromToolbar();
      await helper.waitForOverlay();
      await helper.dragOverlay(10, 10, 500, 500);

      let screenshotExit = TestUtils.topicObserved("screenshots-exit");
      let [expectedWidth, expectedHeight] = await scaleToDevicePixels(
        browser,
        490,
        490
      );
      let clipboardChanged = helper.waitForRawClipboardChange(
        expectedWidth,
        expectedHeight
      );

      
      
      await SimpleTest.promiseFocus(browser);
      EventUtils.synthesizeKey(key, modifiers);

      await clipboardChanged;
      await screenshotExit;

      helper.triggerUIFromToolbar();
      await helper.waitForOverlay();

      let screenshotReady = TestUtils.topicObserved(
        "screenshots-preview-ready"
      );

      let visibleButton = await helper.getPanelButton("#visible-page");
      visibleButton.click();

      await screenshotReady;

      [expectedWidth, expectedHeight] = await scaleToDevicePixels(
        browser,
        contentInfo.clientWidth,
        contentInfo.clientHeight
      );
      clipboardChanged = helper.waitForRawClipboardChange(
        expectedWidth,
        expectedHeight
      );
      screenshotExit = TestUtils.topicObserved("screenshots-exit");

      EventUtils.synthesizeKey(key, modifiers);

      await clipboardChanged;
      await screenshotExit;
    }
  );
}
