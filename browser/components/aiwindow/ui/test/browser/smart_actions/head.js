


"use strict";


Services.scriptloader.loadSubScript(
  new URL("head-common.js", getRootDirectory(gTestPath)).href,
  this
);

const { MonitorPanel } = ChromeUtils.importESModule(
  "moz-src:///browser/components/aiwindow/ui/modules/MonitorPanel.sys.mjs"
);
const AUTO_SUGGEST_PREF = "browser.smartwindow.actionsToolbar.autoSuggest";
const CONSENT_PREF = "browser.smartwindow.tos.consentTime";
const OTHER_URL = "https://example.org/";
const PAGE_URL = "https://example.com/";
const PROMPT_PREF = "browser.smartwindow.actionsToolbar.prompt";
const SUGGESTION = "What is this page about";
const TOOLBAR_ID = "smart-actions-toolbar";
const TOOLBAR_PREF = "browser.smartwindow.actionsToolbar.enabled";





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
  
  [AUTO_SUGGEST_PREF, false],
  ["browser.smartwindow.actionsToolbar.actionCount", 3],
  
  ["browser.smartwindow.actionsToolbar.experimental", true],
  ["browser.smartwindow.actionsToolbar.experimentalMenu", true],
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
  return !win.document.getElementById(TOOLBAR_ID).hidden;
}






function waitForSuggestButton(win, l10nId = "smart-actions-suggest") {
  return waitForToolbar(
    win,
    () => {
      const button = win.document.querySelector(
        `#${TOOLBAR_ID} moz-button[data-l10n-id="${l10nId}"]`
      );
      return isToolbarShown(win) && button;
    },
    `Waiting for the ${l10nId} button`
  );
}







async function respondWithSuggestion(page) {
  const { win } = page;
  const { request, respond } = await askForSuggestions(page);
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






function isSuggestButtonShown(win) {
  return !!win.document.querySelector(
    `#${TOOLBAR_ID} [data-l10n-id^="smart-actions-suggest"]`
  );
}








async function askForSuggestions({ win, engine }) {
  (await waitForSuggestButton(win)).click();
  const { request, respond } = await engine.captureRequest({
    purpose: "chat",
  });
  const { content } = request.args.findLast(message => message.role === "user");
  return { request, content, respond };
}








function suggestionButtons(win) {
  return [
    ...win.document.querySelectorAll(
      `#${TOOLBAR_ID} moz-button:is(:not([data-l10n-id]), [data-l10n-id^="smart-actions-model-"])`
    ),
  ];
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

const KIND_PAGE_URL =
  getRootDirectory(gTestPath).replace(
    "chrome://mochitests/content",
    "https://example.com"
  ) + "smart_actions_page.sjs";
const SUGGEST = ["smart-actions-suggest"];







function useFeaturesWindow() {
  useFilePrefs([
    ["browser.smartwindow.aitab.enabled", true],
    ["browser.smartwindow.agent.enabled", true],
    ["browser.smartwindow.agent.toolbar.enabled", true],
    [
      "browser.smartwindow.agent.supportedRegions",
      JSON.stringify([["US", ["en-*"]]]),
    ],
  ]);
  const page = useToolbarWindow();
  
  useHomeRegion("US");
  beforeEach(() => {
    AIWindowToolbarButtons.updateMonitorRegistration();
  });
  add_setup(() => {
    registerCleanupFunction(() => {
      AIWindowToolbarButtons.updateMonitorRegistration();
    });
  });
  return page;
}





function kindUrl(kind) {
  return `${KIND_PAGE_URL}?kind=${kind}`;
}






function toolbarIds(win) {
  return [...win.document.querySelectorAll(`#${TOOLBAR_ID} moz-button`)].map(
    button => {
      const { id, args } = win.document.l10n.getAttributes(button);
      return args ? [id, args] : id;
    }
  );
}









async function waitForLocalActions(win, ids) {
  const expected = ids.map(id => JSON.stringify(id));
  const shown = () => {
    let next = 0;
    for (const id of toolbarIds(win)) {
      if (JSON.stringify(id) == expected[next]) {
        next++;
      }
    }
    return next == expected.length;
  };
  await waitForToolbar(win, shown, `Waiting for ${expected}`).catch(error => {
    Assert.deepEqual(toolbarIds(win), ids, "The toolbar shows the actions");
    throw error;
  });
}






function hasLocalAction(win, l10nId) {
  return toolbarIds(win).some(id => [id].flat()[0] == l10nId);
}







async function readMetadata(tab) {
  await tab.linkedBrowser.browsingContext.currentWindowGlobal
    .getActor("PageExtractor")
    .getStructuredMetadata();
}





function clickAction(win, l10nId) {
  win.document
    .querySelector(`#${TOOLBAR_ID} moz-button[data-l10n-id="${l10nId}"]`)
    .click();
}
