


"use strict";



Services.scriptloader.loadSubScript(
  "chrome://mochitests/content/browser/browser/components/aiwindow/ui/test/browser/resume/head.js",
  this
);

const SIDEBAR_JOURNEYS_PREF =
  "browser.smartwindow.resumeActivity.sidebar.enabled";
const RESUME_HEADLINE = "Pick up your research";
const MODEL_STARTERS = ["Model starter 1", "Model starter 2"];

const JOURNEY_URL = "https://example.com/1";
const OTHER_JOURNEY_PAGE_URL = "https://example.com/2";
const OTHER_URL = "https://example.org/";

useFilePrefs([
  ...RESUME_ACTIVITY_PREFS,
  [SIDEBAR_JOURNEYS_PREF, true],
  
  ["places.semanticHistory.smartwindow.featureGate", false],
]);









function useSidebarJourneys() {
  const sandbox = useSandbox();
  beforeEach(async () => {
    page.stubs = await stubResumeActivityGeneration(sandbox);
    
    AuthProvider.getToken.restore();
  });
  afterEach(async () => {
    await page.stubs?.cleanup();
    page.stubs = null;
  });

  const page = Object.assign(useAIWindowPerTest({ engine: true }), {
    sandbox,
    stubs: null,
  });
  beforeEach(async () => {
    answerStarterRequests(page.engine, [MODEL_STARTERS.join("\n")]);
    await TestUtils.waitForCondition(
      () => page.stubs.suggestSpy.called,
      "The new tab loads its journeys"
    );
    await page.stubs.suggestSpy.firstCall.returnValue;
  });

  return page;
}

function getSidebarAIWindow(win) {
  return AIWindowUI.findAiWindow(
    win.document.getElementById(AIWindowUI.BROWSER_ID)
  );
}


function querySidebarPrompts(win, selector) {
  const prompts = getSidebarAIWindow(win).shadowRoot.querySelector(
    "smartwindow-prompts"
  );
  return prompts ? [...prompts.shadowRoot.querySelectorAll(selector)] : [];
}

function getPromptLabels(win) {
  return querySidebarPrompts(win, ".sw-prompt-button").map(
    button => button.ariaLabel
  );
}

function waitForResumeChip(win) {
  return TestUtils.waitForCondition(
    () => getPromptLabels(win)[0] === RESUME_HEADLINE,
    "The journey starter should lead the sidebar starters"
  );
}
