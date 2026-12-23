


"use strict";

const ORIG_STATE = SessionStore.getBrowserState();

registerCleanupFunction(async () => {
  await SessionStoreTestUtils.promiseBrowserState(ORIG_STATE);
});

forgetClosedWindows();
forgetSavedTabGroups();

add_task(async function test_saveOpenTabGroupsOnWindowClose() {
  Assert.equal(
    ss.getSavedTabGroups().length,
    0,
    "should start with no saved tab groups"
  );
  Assert.equal(
    ss.getClosedWindowData().length,
    0,
    "should start with no closed windows"
  );

  info("open a new window with 1 standalone tab and 2 tabs in a tab group");
  let win = await promiseNewWindowLoaded();
  let aboutMozillaTab = BrowserTestUtils.addTab(win.gBrowser, "about:mozilla");
  let aboutRobotsTab = BrowserTestUtils.addTab(win.gBrowser, "about:robots");
  let aboutAboutTab = BrowserTestUtils.addTab(win.gBrowser, "about:about");
  const tabGroupToClose = win.gBrowser.addTabGroup(
    [aboutRobotsTab, aboutAboutTab],
    {
      color: "blue",
      label: "about pages",
    }
  );
  const tabGroupToCloseId = tabGroupToClose.id;
  await Promise.all([
    BrowserTestUtils.browserLoaded(
      aboutMozillaTab.linkedBrowser,
      false,
      "about:mozilla"
    ),
    BrowserTestUtils.browserLoaded(
      aboutRobotsTab.linkedBrowser,
      false,
      "about:robots"
    ),
    BrowserTestUtils.browserLoaded(
      aboutAboutTab.linkedBrowser,
      false,
      "about:about"
    ),
  ]);

  await TabStateFlusher.flushWindow(win);

  info("close the window to make sure the tab group gets saved automatically");
  await BrowserTestUtils.closeWindow(win);

  const closedWindowData = SessionStore.getClosedWindowData();
  Assert.equal(closedWindowData.length, 1, "`win` should now be closed");
  Assert.equal(
    closedWindowData[0].groups.length,
    1,
    "should be one tab group in the closed window"
  );
  const tabGroupInClosedWindow = closedWindowData[0].groups[0];
  Assert.equal(
    tabGroupInClosedWindow.id,
    tabGroupToCloseId,
    "closed window tab group should be the one that was in the window"
  );
  Assert.equal(ss.getSavedTabGroups().length, 1, "should be 1 saved tab group");
  Assert.equal(
    ss.getSavedTabGroup(tabGroupToCloseId).id,
    tabGroupInClosedWindow.id,
    "saved tab group should be the same as the tab group in the closed window"
  );

  info(
    "reopen the closed window to make sure that the tab group reopens in the window and is no longer saved"
  );
  win = SessionStore.undoCloseWindow(0);
  await BrowserTestUtils.waitForEvent(win, "SSWindowStateReady");
  await BrowserTestUtils.waitForEvent(
    win.gBrowser.tabContainer,
    "SSTabRestored"
  );

  Assert.equal(
    win.gBrowser.tabGroups.length,
    1,
    "tab group should have been restored"
  );
  Assert.equal(
    win.gBrowser.tabGroups[0].id,
    tabGroupToCloseId,
    "restored tab group should be the one from the closed window"
  );
  Assert.equal(
    ss.getSavedTabGroups().length,
    0,
    "saved tab group should no longer be saved because it should be restored into the reopened window"
  );
  Assert.equal(
    ss.getClosedWindowData().length,
    0,
    "the closed window should have been reopened"
  );

  await TabStateFlusher.flushWindow(win);

  info("close the window again");
  await BrowserTestUtils.closeWindow(win);

  Assert.equal(
    ss.getClosedWindowData()[0].tabs.length,
    4,
    "re-closed window should have 1 new tab from the new window, 1 standalone tab, and 2 tabs in the tab group"
  );
  Assert.equal(
    ss.getClosedWindowData()[0].groups.length,
    1,
    "tab group should still be in the closed window"
  );

  info(
    "open the saved tab group into a different window, which should remove it from the closed window"
  );
  let savedGroupReopened = BrowserTestUtils.waitForEvent(
    window,
    "SSWindowStateReady"
  );
  await SessionStore.openSavedTabGroup(tabGroupToCloseId, window);
  await savedGroupReopened;

  await TabStateFlusher.flushWindow(window);

  Assert.equal(
    ss.getClosedWindowData()[0].tabs.length,
    2,
    "re-closed window should now just have 1 new tab from the new window and 1 standalone tab"
  );
  Assert.equal(
    ss.getClosedWindowData()[0].groups.length,
    0,
    "re-closed window should no longer have tab groups because we opened the saved group into a different window"
  );
  Assert.equal(
    ss.getSavedTabGroups().length,
    0,
    "saved tab group should no longer be saved because it should be restored into the main window"
  );

  info(
    "reopen the closed window, which should no longer have the saved tab group in it since it moved into a different window"
  );
  win = SessionStore.undoCloseWindow(0);
  await BrowserTestUtils.waitForEvent(win, "SSWindowStateReady");
  await BrowserTestUtils.waitForEvent(
    win.gBrowser.tabContainer,
    "SSTabRestored"
  );

  Assert.equal(
    win.gBrowser.openTabs.length,
    2,
    "the re-restored window should have 1 new tab and 1 standalone tab"
  );
  Assert.equal(
    win.gBrowser.tabGroups.length,
    0,
    "the re-restored window should have no tab group"
  );

  info(
    "move the tab group back into the window that we've been opening + closing"
  );
  let savedTabGroup = window.gBrowser.tabGroups[0];
  let savedTabRemoval = BrowserTestUtils.waitForEvent(
    savedTabGroup,
    "TabGroupRemoved"
  );
  win.gBrowser.adoptTabGroup(window.gBrowser.tabGroups[0], { elementIndex: 2 });
  await savedTabRemoval;

  Assert.equal(
    win.gBrowser.openTabs.length,
    4,
    "the re-restored window should have the tab group again after adopting it"
  );

  await TabStateFlusher.flushWindow(win);

  info(
    "close the window and forget it to make sure that the tab group will still be saved even if we forget about the closed window"
  );
  await BrowserTestUtils.closeWindow(win);
  ss.forgetClosedWindow(0);

  Assert.equal(
    ss.getClosedWindowData().length,
    0,
    "the closed window should have been forgotten"
  );
  Assert.equal(
    ss.getSavedTabGroups().length,
    1,
    "but the automatically saved tab group that was in the closed window should remain saved"
  );

  forgetClosedWindows();
  forgetSavedTabGroups();
});

















async function testAddTabToSavedGroupInClosedWindow({
  urlsBeforeGroup = [],
  urlsAfterGroup = [],
  urlsToAdd = ["about:mozilla"],
  addAsSplitView = false,
  selectedUrl,
}) {
  const groupUrls = ["about:robots", "about:about"];
  const allUrls = [...urlsBeforeGroup, ...groupUrls, ...urlsAfterGroup];
  const tabUrl = tab => tab.linkedBrowser.currentURI.spec;

  let win = await promiseNewWindowLoaded();
  let initialTab = win.gBrowser.selectedTab;
  let tabs = allUrls.map(url => BrowserTestUtils.addTab(win.gBrowser, url));
  let groupTabs = tabs.slice(
    urlsBeforeGroup.length,
    urlsBeforeGroup.length + groupUrls.length
  );
  const tabGroupId = win.gBrowser.addTabGroup(groupTabs, {
    label: "about pages",
    insertBefore: groupTabs[0],
  }).id;
  await Promise.all(
    tabs.map((tab, i) =>
      BrowserTestUtils.browserLoaded(tab.linkedBrowser, false, allUrls[i])
    )
  );
  win.gBrowser.selectedTab = tabs[allUrls.indexOf(selectedUrl)];
  BrowserTestUtils.removeTab(initialTab);
  await TabStateFlusher.flushWindow(win);
  await BrowserTestUtils.closeWindow(win);

  info("add tabs from another window to the saved group and close them");
  let tabsToAdd = urlsToAdd.map(url =>
    BrowserTestUtils.addTab(window.gBrowser, url)
  );
  await Promise.all(
    tabsToAdd.map((tab, i) =>
      BrowserTestUtils.browserLoaded(tab.linkedBrowser, false, urlsToAdd[i])
    )
  );
  let splitViewId;
  if (addAsSplitView) {
    splitViewId = window.gBrowser.addTabSplitView(tabsToAdd).splitViewId;
  }
  await Promise.all(
    tabsToAdd.map(tab => TabStateFlusher.flush(tab.linkedBrowser))
  );
  ss.addTabsToSavedGroup(tabGroupId, tabsToAdd);
  tabsToAdd.forEach(tab => BrowserTestUtils.removeTab(tab));

  info("reopen the closed window");
  win = ss.undoCloseWindow(0);
  await BrowserTestUtils.waitForEvent(win, "SSWindowStateReady");
  await BrowserTestUtils.waitForEvent(
    win.gBrowser.tabContainer,
    "SSTabRestored"
  );

  Assert.equal(win.gBrowser.tabGroups.length, 1, "tab group was restored");
  Assert.deepEqual(
    win.gBrowser.tabs.map(tabUrl),
    [...urlsBeforeGroup, ...groupUrls, ...urlsToAdd, ...urlsAfterGroup],
    "the added tabs are right after the group's last tab"
  );
  Assert.deepEqual(
    win.gBrowser.tabGroups[0].tabs.map(tabUrl),
    [...groupUrls, ...urlsToAdd],
    "the added tabs are in the group"
  );
  if (addAsSplitView) {
    let splitView = win.gBrowser.tabGroups[0].tabs.at(-1).splitview;
    Assert.equal(
      splitView?.tabs.length,
      urlsToAdd.length,
      "the added tabs are in a split view"
    );
    Assert.equal(
      splitView?.splitViewId,
      splitViewId,
      "the split view keeps its id"
    );
  }
  Assert.equal(
    tabUrl(win.gBrowser.selectedTab),
    selectedUrl,
    "the same tab is still selected"
  );
  Assert.equal(ss.getSavedTabGroups().length, 0, "group is no longer saved");

  await BrowserTestUtils.closeWindow(win);
  forgetClosedWindows();
  forgetSavedTabGroups();
}

add_task(async function test_addTabToSavedGroupInClosedWindow_onlyGroup() {
  await testAddTabToSavedGroupInClosedWindow({
    selectedUrl: "about:about",
  });
});

add_task(
  async function test_addTabToSavedGroupInClosedWindow_ungroupedNeighbors() {
    await testAddTabToSavedGroupInClosedWindow({
      urlsBeforeGroup: ["about:mozilla?before"],
      urlsAfterGroup: ["about:license"],
      selectedUrl: "about:license",
    });
  }
);

add_task(async function test_addTabToSavedGroupInClosedWindow_multipleTabs() {
  await testAddTabToSavedGroupInClosedWindow({
    urlsBeforeGroup: ["about:mozilla?before"],
    urlsAfterGroup: ["about:license"],
    urlsToAdd: ["about:buildconfig", "about:networking", "about:logging"],
    selectedUrl: "about:license",
  });
});

add_task(async function test_addTabToSavedGroupInClosedWindow_splitView() {
  await testAddTabToSavedGroupInClosedWindow({
    urlsToAdd: ["about:buildconfig", "about:networking"],
    addAsSplitView: true,
    selectedUrl: "about:about",
  });
});





add_task(async function test_dontSaveAfterAdoptingGroup() {
  let win = await promiseNewWindowLoaded();
  let state = ss.getCurrentState();
  Assert.ok(!state.savedGroups.length, "savedGroups starts empty");

  let tab1 = BrowserTestUtils.addTab(win.gBrowser, "about:mozilla");
  await BrowserTestUtils.browserLoaded(tab1.linkedBrowser);
  await TabStateFlusher.flush(tab1.linkedBrowser);
  let group1 = win.gBrowser.addTabGroup([tab1]);
  await BrowserTestUtils.removeTab(win.gBrowser.tabs[0]);
  let windowUnloaded = BrowserTestUtils.waitForEvent(win, "unload");
  gBrowser.adoptTabGroup(group1);
  await windowUnloaded;
  state = ss.getCurrentState();
  Assert.ok(!state.savedGroups.length, "savedGroups is still empty");
});



add_task(async function test_dontSaveAfterDeletingLastGroupInWindow() {
  let win = await promiseNewWindowLoaded();
  let state = ss.getCurrentState();
  Assert.ok(!state.savedGroups.length, "savedGroups starts empty");
  let tab1 = BrowserTestUtils.addTab(win.gBrowser, "about:mozilla");
  await BrowserTestUtils.browserLoaded(tab1.linkedBrowser);
  await TabStateFlusher.flush(tab1.linkedBrowser);
  let group1 = win.gBrowser.addTabGroup([tab1]);
  await BrowserTestUtils.removeTab(win.gBrowser.tabs[0]);

  await win.gBrowser.removeTabGroup(group1);

  Assert.ok(!win.closed, "the window is still open");
  state = ss.getCurrentState();
  Assert.ok(!state.savedGroups.length, "savedGroups is still empty");
  await BrowserTestUtils.closeWindow(win);
});




add_task(async function test_dontSaveWhenDeletingTheGroupClosesTheWindow() {
  let win = await promiseNewWindowLoaded();
  let state = ss.getCurrentState();
  Assert.ok(!state.savedGroups.length, "savedGroups starts empty");
  let tab1 = BrowserTestUtils.addTab(win.gBrowser, "about:mozilla");
  await BrowserTestUtils.browserLoaded(tab1.linkedBrowser);
  await TabStateFlusher.flush(tab1.linkedBrowser);
  let group1 = win.gBrowser.addTabGroup([tab1]);
  await BrowserTestUtils.removeTab(win.gBrowser.tabs[0]);
  let windowUnloaded = BrowserTestUtils.waitForEvent(win, "unload");
  win.gBrowser.removeTabGroup(group1, { closeWindowWithLastTab: true });
  await windowUnloaded;
  state = ss.getCurrentState();
  Assert.ok(!state.savedGroups.length, "savedGroups is still empty");
});
