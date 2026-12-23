


"use strict";



ChromeUtils.defineESModuleGetters(this, {
  ContentBlockingAllowList:
    "moz-src:///toolkit/components/antitracking/ContentBlockingAllowList.sys.mjs",
  RemoteSettings: "resource://services-settings/remote-settings.sys.mjs",
  BrowserTestUtils: "resource://testing-common/BrowserTestUtils.sys.mjs",
  ExperimentAPI: "resource://nimbus/ExperimentAPI.sys.mjs",
  NimbusTestUtils: "resource://testing-common/NimbusTestUtils.sys.mjs",
  PlacesUtils: "resource://gre/modules/PlacesUtils.sys.mjs",
  UrlClassifierTestUtils:
    "resource://testing-common/UrlClassifierTestUtils.sys.mjs",
});

const TRACKING_PAGE =
  
  "http://tracking.example.org/browser/browser/base/content/test/browser-protectionsUI/trackingPage.html";






const OTHER_HOST_TRACKING_PAGE =
  
  "http://another-tracking.example.net/browser/browser/base/content/test/browser-protectionsUI/trackingPage.html";



const NO_CONTENT_URL =
  
  "http://another-tracking.example.net/browser/browser/base/content/test/browser-trustPanel/navigation.sjs";

const TEST_BREACH = {
  
  AddedDate: Temporal.Now.plainDateTimeISO().toString(),
  BreachDate: Temporal.Now.plainDateISO().toString(),
  Domain: "example.org",
  Name: "TestBreach",
  PwnCount: 42,
  DataClasses: ["Email addresses", "Passwords"],
  _status: "synced",
  id: "047940fe-d2fd-4314-b636-b4a952ee1234",
  last_modified: "1541615610052",
  schema: "1541615609018",
};

add_setup(async function setup() {
  await RemoteSettings("fxmonitor-breaches").emit("sync", {
    data: { current: [TEST_BREACH] },
  });

  await SpecialPowers.pushPrefEnv({
    set: [
      ["browser.urlbar.trustPanel.featureGate", true],
      ["browser.urlbar.trustPanel.breachAlerts", true],
      [
        "urlclassifier.features.cryptomining.blacklistHosts",
        "cryptomining.example.com",
      ],
      [
        "urlclassifier.features.cryptomining.annotate.blacklistHosts",
        "cryptomining.example.com",
      ],
      [
        "urlclassifier.features.fingerprinting.blacklistHosts",
        "fingerprinting.example.com",
      ],
      [
        "urlclassifier.features.fingerprinting.annotate.blacklistHosts",
        "fingerprinting.example.com",
      ],
      
      
      
      
      ["urlclassifier.trackingSkipURLs", "*://trackertest.org/*"],
      ["urlclassifier.trackingAnnotationSkipURLs", "*://trackertest.org/*"],
      
      
      ["ui.prefersReducedMotion", 0],
    ],
  });
  await UrlClassifierTestUtils.addTestHostsFromPrefs();

  
  
  
  await new Promise(r => setTimeout(r, 500));

  registerCleanupFunction(async () => {
    
    
    
    await Promise.all(
      trustIconContainer()
        .getAnimations({ subtree: true })
        .map(anim => anim.finished.catch(() => {}))
    );
    await UrlClassifierTestUtils.cleanupTestTrackers();
    await PlacesUtils.history.clear();
    Services.prefs.clearUserPref("browser.urlbar.trackerCountShown");
  });
});

function trustIconContainer() {
  return document.getElementById("trust-icon-container");
}

async function waitForTrustIconClass(className, message) {
  await TestUtils.waitForCondition(
    () => trustIconContainer()?.classList.contains(className),
    message,
    100,
    100
  );
}

async function waitForTrustIconWithoutClass(className, message) {
  await TestUtils.waitForCondition(
    () => !trustIconContainer()?.classList.contains(className),
    message,
    100,
    100
  );
}









async function waitForContentBlockingLog(browser) {
  await TestUtils.waitForCondition(
    () => Object.keys(JSON.parse(browser.getContentBlockingLog())).length,
    "Waiting for the content-blocking log to record the blocked tracker"
  );
}

async function toggleTrackerCount() {
  const popup = window.document.getElementById("trustpanel-popup");
  if (popup?.state != "open") {
    await UrlbarTestUtils.openTrustPanel(window);
  }

  EventUtils.synthesizeMouseAtCenter(
    window.document.getElementById("trackercount-toggle"),
    {},
    window
  );
}

function trackerCountShortform() {
  return document.getElementById("trust-icon-tracker-count-shortform")
    .textContent;
}
