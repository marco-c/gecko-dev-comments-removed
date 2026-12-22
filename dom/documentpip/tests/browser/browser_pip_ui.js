


"use strict";

const { CustomTitlebar } = ChromeUtils.importESModule(
  "moz-src:///browser/modules/CustomTitlebar.sys.mjs"
);
const { UrlbarTestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/UrlbarTestUtils.sys.mjs"
);


let tab, chromePiP;
add_setup(async function open_pip() {
  [tab, chromePiP] = await newTabWithPiP();
});
registerCleanupFunction(async function close_pip() {
  await BrowserTestUtils.closeWindow(chromePiP);
  BrowserTestUtils.removeTab(tab);
});

add_task(async function pip_urlbar_shows_readonly_opener_url() {
  
  const expectedURL = UrlbarTestUtils.trimURL(
    tab.linkedBrowser.currentURI.spec
  );
  is(chromePiP.gURLBar.value, expectedURL, "PiP urlbar shows opener url");
  ok(chromePiP.gURLBar.readOnly, "Location bar is read-only in PiP");

  
  const onLocationChange = BrowserTestUtils.waitForLocationChange(
    chromePiP.gBrowser,
    "about:blank#0"
  );
  await SpecialPowers.spawn(chromePiP.gBrowser.selectedBrowser, [], () => {
    content.location.href = "about:blank#0";
  });
  await onLocationChange;
  is(chromePiP.gURLBar.value, expectedURL, "PiP urlbar shows opener url");
});

add_task(async function pip_alwaysontop_chromeFlag() {
  
  
  const chromeFlags = chromePiP.docShell.treeOwner
    .QueryInterface(Ci.nsIInterfaceRequestor)
    .getInterface(Ci.nsIAppWindow).chromeFlags;
  ok(
    chromeFlags & Ci.nsIWebBrowserChrome.CHROME_ALWAYS_ON_TOP,
    "PiP has alwaysontop chrome flag"
  );
});

const isVisible = el => el.checkVisibility();

add_task(async function pip_ui_buttons() {
  let buttons = Array.from(
    chromePiP.document.querySelectorAll("button, toolbarbutton, [role=button]")
  ).filter(isVisible);

  
  const tabsToolbar = chromePiP.document.getElementById("TabsToolbar");
  buttons = buttons.filter(btn => !tabsToolbar.contains(btn));

  
  
  
  
  const expectedButtons = [
    "#trust-icon-container",
    "#document-pip-return-to-opener-button",
  ];

  if (
    AppConstants.platform !== "macosx" &&
    CustomTitlebar.forWindow(chromePiP).enabled
  ) {
    
    expectedButtons.push(".titlebar-close");
  }

  buttons.forEach(btn => {
    const match = expectedButtons.find(sel => btn.matches(sel));
    Assert.ok(
      !!match,
      `Expected '<id="${btn.id}" class="${btn.classList}">' to be ${match ? "" : "not"} visible for PiP`
    );
  });

  Assert.equal(
    expectedButtons.length,
    buttons.length,
    "Should have the expected number of visible buttons"
  );
});

add_task(async function pip_titlebar() {
  ok(
    chromePiP.document.getElementById("TabsToolbar").collapsed,
    "PiP should have no tab bar"
  );

  const customTitlebar = CustomTitlebar.forWindow(chromePiP);
  const expected =
    customTitlebar.systemSupported && Services.appinfo.drawInTitlebar;
  is(expected, customTitlebar.enabled);

  if (!expected) {
    ok(true, "Configuration doesn't support a custom titlebar");
    return;
  }

  ok(
    chromePiP.document.getElementById("nav-bar").matches(".browser-titlebar"),
    "PiP should use a custom titlebar"
  );

  
  
  const spacers = Array.from(
    chromePiP.document.querySelectorAll(".titlebar-spacer")
  );

  ok(spacers.some(isVisible), "At least one spacer is visible");

  
  const returnButton = chromePiP.document.getElementById(
    "document-pip-return-to-opener-button"
  );
  spacers.filter(isVisible).forEach(spacer => {
    ok(
      spacer.compareDocumentPosition(returnButton) &
        Node.DOCUMENT_POSITION_FOLLOWING,
      "No spacer should follow the return btn"
    );
  });
});

add_task(async function pip_reload_disabled() {
  const reloadCommand = chromePiP.document.getElementById("Browser:Reload");
  ok(reloadCommand.hasAttribute("disabled"), "Reload command is disabled");

  
  EventUtils.synthesizeKey("VK_F5", {}, chromePiP);

  const pipClosed = await SpecialPowers.spawn(tab.linkedBrowser, [], () => {
    return content.documentPictureInPicture.window?.closed;
  });
  ok(!pipClosed, "F5 should not close the PiP");
});

add_task(async function pip_bookmark_disabled() {
  const bookmarkCommand = chromePiP.document.getElementById(
    "Browser:AddBookmarkAs"
  );
  ok(bookmarkCommand.hasAttribute("disabled"), "Bookmark command is disabled");
});

async function withContextMenu(browser, fn) {
  const win = browser.documentGlobal;
  const contextMenu = win.document.getElementById("contentAreaContextMenu");
  const popupShown = BrowserTestUtils.waitForEvent(contextMenu, "popupshown");
  BrowserTestUtils.synthesizeMouse(
    null,
    0,
    0,
    { type: "contextmenu" },
    browser
  );
  await popupShown;
  await fn(win.document);
  const popupHidden = BrowserTestUtils.waitForEvent(contextMenu, "popuphidden");
  contextMenu.hidePopup();
  await popupHidden;
}

add_task(async function pip_context_menu_items_hidden() {
  const ids = [
    "context-back",
    "context-forward",
    "context-reload",
    "context-bookmarkpage",
    "context-viewsource",
    "context-ask-chat",
  ];

  await withContextMenu(tab.linkedBrowser, doc => {
    for (const id of ids) {
      ok(isVisible(doc.getElementById(id)), `Sanity: ${id} is visible in tab`);
    }
  });

  await withContextMenu(chromePiP.gBrowser.selectedBrowser, doc => {
    for (const id of ids) {
      ok(!isVisible(doc.getElementById(id)), `${id} is not visible in PiP`);
    }
  });
});
