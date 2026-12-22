









const URL =
  "http://mochi.test:8888/browser/docshell/test/browser/file_bug670318.html";



let gListener;

async function test_body(browser) {
  let history = browser.browsingContext.sessionHistory;
  let count = 0;

  let testDone = {};
  testDone.promise = new Promise(resolve => {
    testDone.resolve = resolve;
  });

  gListener = {
    async OnHistoryNewEntry(aNewURI) {
      if (aNewURI.spec == URL && 5 == ++count) {
        history.removeSHistoryListener(gListener);
        let loaded = BrowserTestUtils.browserLoaded(browser);
        SpecialPowers.spawn(browser, [], () => {
          content.location.reload();
        });
        await loaded;
        Assert.less(history.index, history.count, "history.index is valid");
        testDone.resolve();
      }
    },

    OnHistoryReload: () => true,
    OnHistoryGotoIndex: () => {},
    OnHistoryPurge: () => {},
    OnHistoryReplaceEntry: () => {
      
      
      
      ++count;
      
      
    },

    QueryInterface: ChromeUtils.generateQI([
      "nsISHistoryListener",
      "nsISupportsWeakReference",
    ]),
  };

  history.addSHistoryListener(gListener);
  BrowserTestUtils.startLoadingURIString(browser, URL);

  await testDone.promise;
}

add_task(async function test() {
  await BrowserTestUtils.withNewTab(
    { gBrowser, url: "about:blank" },
    test_body
  );
});
