"use strict";






const HTTP_URL =
  
  "http://example.com/browser/netwerk/cookie/test/browser/file_empty.html";

add_setup(async function () {
  await SpecialPowers.pushPrefEnv({
    set: [
      ["dom.cookieStore.enabled", true],
      ["dom.security.https_first", false],
      ["dom.serviceWorkers.enabled", true],
      ["dom.serviceWorkers.testing.enabled", true],
      ["dom.serviceWorkers.idle_timeout", 300000],
    ],
  });

  Services.cookies.removeAll();
  registerCleanupFunction(() => {
    Services.cookies.removeAll();
  });
});

function registerSW(browser) {
  return SpecialPowers.spawn(browser, [], async () => {
    let reg = await content.navigator.serviceWorker.register(
      "serviceWorker_cookieChange.js"
    );
    await ContentTaskUtils.waitForCondition(
      () => reg.active && reg.active.state === "activated",
      "The service worker is activated"
    );
    await ContentTaskUtils.waitForCondition(
      () => content.navigator.serviceWorker.controller,
      "The service worker controls the document"
    );
  });
}

function unregisterSW(browser) {
  return SpecialPowers.spawn(browser, [], async () => {
    for (const reg of await content.navigator.serviceWorker.getRegistrations()) {
      await reg.unregister();
    }
  });
}

function askSW(browser, message) {
  return SpecialPowers.spawn(browser, [message], message => {
    return new content.Promise(resolve => {
      content.navigator.serviceWorker.addEventListener(
        "message",
        event => resolve(Array.from(event.data)),
        { once: true }
      );
      content.navigator.serviceWorker.controller.postMessage(message);
    });
  });
}

function addCookie(name, value, secure) {
  Services.cookies.add(
    "example.com",
    "/",
    name,
    value,
    secure,
    false ,
    true ,
    Date.now() + 24 * 60 * 60 * 1000,
    {},
    secure ? Ci.nsICookie.SAMESITE_NONE : Ci.nsICookie.SAMESITE_LAX,
    secure ? Ci.nsICookie.SCHEME_HTTPS : Ci.nsICookie.SCHEME_HTTP
  );
}

add_task(async function test_http_sw_does_not_receive_secure_cookies() {
  await using cleanup = new AsyncDisposableStack();
  let tab = await BrowserTestUtils.openNewForegroundTab(gBrowser, HTTP_URL);
  cleanup.defer(() => BrowserTestUtils.removeTab(tab));
  await registerSW(tab.linkedBrowser);
  cleanup.defer(() => unregisterSW(tab.linkedBrowser));

  let subscriptions = await askSW(tab.linkedBrowser, { action: "subscribe" });
  Assert.deepEqual(
    subscriptions,
    ["public", "secret"],
    "The HTTP ServiceWorker is subscribed"
  );

  
  
  
  addCookie("secret", "secureValue", true);
  addCookie("public", "insecureValue", false);

  let changes = await askSW(tab.linkedBrowser, {
    action: "changes",
    name: "public",
  });
  ok(
    changes.includes("public=insecureValue"),
    "The ServiceWorker receives the non-Secure cookie change"
  );

  ok(
    !changes.some(c => c.startsWith("secret=")),
    `The Secure cookie change is not sent to an HTTP ServiceWorker (${changes})`
  );
});
