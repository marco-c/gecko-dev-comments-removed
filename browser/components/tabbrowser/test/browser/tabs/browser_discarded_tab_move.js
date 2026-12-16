


"use strict";








add_task(async function test_discarded_tab_swapBrowsersAndCloseOther() {
  info("Testing discarded attribute preservation in swapBrowsersAndCloseOther");

  
  let discardedTab = BrowserTestUtils.addTab(gBrowser, "https://example.com");

  
  await BrowserTestUtils.browserLoaded(discardedTab.linkedBrowser);

  
  await gBrowser.prepareDiscardBrowser(discardedTab);
  gBrowser.discardBrowser(discardedTab, { forceDiscard: true });

  ok(
    discardedTab.hasAttribute("discarded"),
    "Tab should have discarded attribute"
  );
  ok(
    discardedTab.hasAttribute("discarded-skip-on-close"),
    "Tab should have discarded-skip-on-close attribute"
  );

  
  let newTab = BrowserTestUtils.addTab(gBrowser, "about:blank");

  
  let attrChangePromise = BrowserTestUtils.waitForEvent(
    newTab,
    "TabAttrModified",
    false,
    event =>
      event.detail.changed.includes("discarded") &&
      event.detail.changed.includes("discarded-skip-on-close")
  );

  
  let swapSuccess = gBrowser.swapBrowsersAndCloseOther(newTab, discardedTab);
  ok(swapSuccess, "swapBrowsersAndCloseOther should succeed");

  
  await attrChangePromise;

  
  ok(
    newTab.hasAttribute("discarded"),
    "New tab should have the discarded attribute after swap"
  );
  ok(
    newTab.hasAttribute("discarded-skip-on-close"),
    "New tab should have the discarded-skip-on-close attribute after swap"
  );

  
  BrowserTestUtils.removeTab(newTab);
});

add_task(async function test_discarded_tab_adoptTab() {
  info("Testing discarded attribute preservation in adoptTab");

  
  let newWin = await BrowserTestUtils.openNewBrowserWindow();

  
  let discardedTab = BrowserTestUtils.addTab(
    gBrowser,
    "https://example.com/test"
  );

  
  await BrowserTestUtils.browserLoaded(discardedTab.linkedBrowser);

  
  await gBrowser.prepareDiscardBrowser(discardedTab);
  gBrowser.discardBrowser(discardedTab, { forceDiscard: true });

  ok(
    discardedTab.hasAttribute("discarded"),
    "Tab should have discarded attribute"
  );
  ok(
    discardedTab.hasAttribute("discarded-skip-on-close"),
    "Tab should have discarded-skip-on-close attribute"
  );

  
  let adoptedTab = newWin.gBrowser.adoptTab(discardedTab);

  ok(adoptedTab, "adoptTab should succeed");
  ok(
    adoptedTab.hasAttribute("discarded"),
    "Adopted tab should preserve the discarded attribute"
  );
  ok(
    adoptedTab.hasAttribute("discarded-skip-on-close"),
    "Adopted tab should preserve the discarded-skip-on-close attribute"
  );

  
  ok(
    discardedTab.closing || !discardedTab.parentNode,
    "Original tab should be closed or removed"
  );

  
  await BrowserTestUtils.closeWindow(newWin);
});

add_task(async function test_discarded_with_other_attributes() {
  info("Testing discarded attribute with other attributes during swap");

  
  let multiAttrTab = BrowserTestUtils.addTab(gBrowser, "https://example.com");

  
  await BrowserTestUtils.browserLoaded(multiAttrTab.linkedBrowser);

  await gBrowser.prepareDiscardBrowser(multiAttrTab);
  gBrowser.discardBrowser(multiAttrTab, { forceDiscard: true }); 

  
  
  multiAttrTab.setAttribute("soundplaying", "true");
  ok(multiAttrTab.hasAttribute("discarded"), "Tab should be discarded");
  ok(
    multiAttrTab.hasAttribute("discarded-skip-on-close"),
    "Tab should have discarded-skip-on-close attribute"
  );

  
  let targetTab = BrowserTestUtils.addTab(gBrowser, "about:blank");

  
  let swapSuccess = gBrowser.swapBrowsersAndCloseOther(targetTab, multiAttrTab);
  ok(swapSuccess, "Swap should succeed");

  
  ok(
    targetTab.hasAttribute("discarded"),
    "Target tab should have discarded attribute"
  );
  ok(
    targetTab.hasAttribute("discarded-skip-on-close"),
    "Target tab should have discarded-skip-on-close attribute"
  );
  ok(
    targetTab.hasAttribute("soundplaying"),
    "Target tab should have soundplaying attribute"
  );

  
  BrowserTestUtils.removeTab(targetTab);
});

add_task(async function test_discarded_with_extData_preserved() {
  info("Testing discarded tab preserves extData when moved to new window");

  
  let tabWithExtData = BrowserTestUtils.addTab(gBrowser, "https://example.com");
  await BrowserTestUtils.browserLoaded(tabWithExtData.linkedBrowser);
  SessionStore.setCustomTabValue(tabWithExtData, "some-data", "hello-moz");

  
  is(
    SessionStore.getCustomTabValue(tabWithExtData, "some-data"),
    "hello-moz",
    "extData exists before the move"
  );

  await gBrowser.prepareDiscardBrowser(tabWithExtData);
  gBrowser.discardBrowser(tabWithExtData, { forceDiscard: true });

  is(
    JSON.parse(SessionStore.getTabState(tabWithExtData)).extData?.["some-data"],
    "hello-moz",
    "Discarded tab state has extData before the move"
  );

  let newWin = await BrowserTestUtils.openNewBrowserWindow();
  let adopted = newWin.gBrowser.adoptTab(tabWithExtData);

  is(
    newWin.SessionStore.getCustomTabValue(adopted, "some-data"),
    "hello-moz",
    "Adopted tab keeps its extData"
  );
  is(
    JSON.parse(newWin.SessionStore.getTabState(adopted)).extData?.["some-data"],
    "hello-moz",
    "Adopted tab state has extData after the move"
  );

  await BrowserTestUtils.closeWindow(newWin);
});
