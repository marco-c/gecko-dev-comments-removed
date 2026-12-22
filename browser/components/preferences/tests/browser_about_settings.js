


"use strict";

add_task(async function test_openPreferences_aboutSettings() {
  await BrowserTestUtils.withNewTab(
    {
      gBrowser,
      url: "about:settings",
    },
    async () => {
      is(
        gBrowser.currentURI.spec,
        "about:settings",
        "about:settings should open normally"
      );

      
      await openPreferences("paneSync");

      is(
        gBrowser.currentURI.spec,
        "about:settings#sync",
        "openPreferences should keep about:settings"
      );
    }
  );
});
