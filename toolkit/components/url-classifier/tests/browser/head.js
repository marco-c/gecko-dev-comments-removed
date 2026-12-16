



"use strict";

const TEST_DOMAIN = "https://example.com/";
const TEST_PATH = "browser/toolkit/components/url-classifier/tests/browser/";
const TEST_PAGE = TEST_DOMAIN + TEST_PATH + "page.html";

async function loadImage(browser, url) {
  return SpecialPowers.spawn(browser, [url], page => {
    return new Promise(resolve => {
      let image = new content.Image();
      image.src = page + "?" + Math.random();
      image.onload = _ => resolve(true);
      image.onerror = _ => resolve(false);
    });
  });
}

function checkChannelClassificationsFlags(expectedURLPrePath, flags) {
  return TestUtils.topicObserved("http-on-modify-request", subject => {
    let httpChannel = subject.QueryInterface(Ci.nsIHttpChannel);

    if (!httpChannel.URI.spec.startsWith(expectedURLPrePath)) {
      
      
      
      return false;
    }

    ok(
      subject.QueryInterface(Ci.nsIClassifiedChannel).classificationFlags &
        flags,
      "Classification flags should match expected"
    );

    return true;
  });
}

async function waitForExceptionListServiceSynced(featureName, urlPattern) {
  info(
    `Waiting for the exception list service to initialize for ${urlPattern}`
  );
  let classifier = Cc["@mozilla.org/url-classifier/dbservice;1"].getService(
    Ci.nsIURIClassifier
  );
  let feature = classifier.getFeatureByName(featureName);
  await TestUtils.waitForCondition(() => {
    let entries = feature.exceptionList.testGetEntries();
    if (urlPattern == null) {
      return entries.length === 0;
    }
    return entries.some(entry => entry.urlPattern === urlPattern);
  }, "Exception list service initialized");
}




async function withSiteSpecificException(
  aUrlPattern,
  aTopLevelUrlPattern,
  aCallback
) {
  const { RemoteSettings } = ChromeUtils.importESModule(
    "resource://services-settings/remote-settings.sys.mjs"
  );
  const featureName = "tracking-annotation";
  let client = RemoteSettings("url-classifier-exceptions");
  let db = client.db;
  await db.clear();

  let entry = await db.create({
    category: "internal-pref",
    urlPattern: aUrlPattern,
    classifierFeatures: [featureName],
    topLevelUrlPattern: aTopLevelUrlPattern,
  });

  await db.importChanges({}, Date.now());
  client.emit("sync", { data: { current: [entry] } });
  await waitForExceptionListServiceSynced(featureName, aUrlPattern);

  try {
    await aCallback();
  } finally {
    await db.clear();
    await db.importChanges({}, Date.now());
    client.emit("sync", { data: { current: [] } });
    await waitForExceptionListServiceSynced(featureName, null);
  }
}
