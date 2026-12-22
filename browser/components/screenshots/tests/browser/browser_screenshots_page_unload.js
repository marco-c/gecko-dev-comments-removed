


"use strict";

const SCREENSHOTS_EVENTS = [
  { event: "startedToolbarButton" },
  { event: "canceledNavigation" },
];

add_task(async function test() {
  Services.fog.testResetFOG();
  await BrowserTestUtils.withNewTab(
    {
      gBrowser,
      url: SHORT_TEST_PAGE,
    },
    async browser => {
      await clearAllTelemetryEvents();

      let helper = new ScreenshotsHelper(browser);

      
      helper.triggerUIFromToolbar();
      await helper.waitForOverlay();

      await SpecialPowers.spawn(browser, [], () => {
        content.location.reload();
      });

      await helper.waitForOverlayClosed();

      await assertScreenshotsEvents(SCREENSHOTS_EVENTS);
    }
  );
});
