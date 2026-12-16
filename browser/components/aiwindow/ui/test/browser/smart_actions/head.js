


"use strict";


Services.scriptloader.loadSubScript(
  new URL("head-common.js", getRootDirectory(gTestPath)).href,
  this
);

const TOOLBAR_PREF = "browser.smartwindow.actionsToolbar.enabled";
const PROMPT_PREF = "browser.smartwindow.actionsToolbar.prompt";
const CONSENT_PREF = "browser.smartwindow.tos.consentTime";
const TOOLBAR_ID = "smart-actions-toolbar";
const PAGE_URL = "https://example.com/";
const OTHER_URL = "https://example.org/";
const SUGGESTION = "What is this page about";





function chatActions(...labels) {
  return JSON.stringify({
    actions: labels.map(label => ({ type: "chat", label })),
  });
}





function customPrompt(template) {
  return [PROMPT_PREF, template];
}

useFilePrefs([
  [TOOLBAR_PREF, true],
  ["browser.smartwindow.actionsToolbar.actionCount", 3],
  [CONSENT_PREF, 1],
  
  customPrompt("Suggest for {url}"),
  ["browser.smartwindow.sidebar.openByDefault", false],
]);










function useToolbarWindow() {
  const page = new AIWindowTestPage(useMockEngine());
  page.tab = null;

  add_setup(async () => {
    page.win = await withMockedEngines(openSharedAIWindow);
    page.tab = page.win.gBrowser.selectedTab;
  });

  afterEach(async () => {
    await closeOpenPopups(page.win);
    if (AIWindowUI.isSidebarOpen(page.win)) {
      AIWindowUI.closeSidebar(page.win);
    }
  });

  return page;
}

let pageCount = 0;




function newPageUrl() {
  return `${PAGE_URL}?${++pageCount}`;
}

function isToolbarShown(win) {
  const toolbar = win.document.getElementById(TOOLBAR_ID);
  return !!toolbar && !toolbar.hidden;
}







async function respondWithSuggestion({ win, engine }) {
  const { request, respond } = await engine.captureRequest({
    purpose: "chat",
  });
  respond(chatActions(SUGGESTION));
  const button = await waitForToolbar(
    win,
    () =>
      suggestionButtons(win).find(candidate => candidate.label === SUGGESTION),
    "Waiting for the suggestion to render"
  );
  return { request, button };
}










function waitForToolbar(win, condition, msg) {
  return waitForChange(win.document.getElementById(TOOLBAR_ID), condition, msg);
}





function suggestionButtons(win) {
  return [...win.document.querySelectorAll(`#${TOOLBAR_ID} moz-button`)];
}

function suggestionLabels(win) {
  return suggestionButtons(win).map(button => button.label);
}

function loadInTab(tab, uriString) {
  return BrowserTestUtils.loadURIString({
    browser: tab.linkedBrowser,
    uriString,
  });
}
