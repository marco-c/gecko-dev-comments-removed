


"use strict";

const FROZEN_PAGE_HTML = `<script>onmessage = () => { while (true) {} };</script>`;

add_task(async function () {
  
  
  await SpecialPowers.pushPrefEnv({
    set: [
      ["dom.max_script_run_time", 1],
      ["dom.max_script_run_time.require_critical_input", false],
    ],
  });

  const initialTab = BrowserTestUtils.addTab(
    gBrowser,
    "https://example.com/document-builder.sjs?html=test-devtools-hang"
  );
  const frozenTab = BrowserTestUtils.addTab(
    gBrowser,
    "https://example.net/document-builder.sjs?html=" +
      encodeURIComponent(FROZEN_PAGE_HTML)
  );
  gBrowser.selectedTab = frozenTab;
  await BrowserTestUtils.browserLoaded(frozenTab.linkedBrowser);
  isnot(
    initialTab.linkedBrowser.browsingContext.currentWindowGlobal.osPid,
    frozenTab.linkedBrowser.browsingContext.currentWindowGlobal.osPid,
    "The two tabs are loaded in distinct processes"
  );

  const isFrozenTabReport = report =>
    report.QueryInterface(Ci.nsIHangReport).scriptBrowser ==
    frozenTab.linkedBrowser;
  const onHangReport = TestUtils.topicObserved(
    "process-hang-report",
    isFrozenTabReport
  );
  let resumed = false;
  const onHangCleared = TestUtils.topicObserved(
    "clear-hang-report",
    isFrozenTabReport
  ).then(() => {
    resumed = true;
  });

  
  await SpecialPowers.spawn(frozenTab.linkedBrowser, [], () => {
    content.postMessage("freeze", "*");
  });
  const [hangReport] = await onHangReport;

  
  gBrowser.selectedTab = initialTab;

  
  const toolbox = await gDevTools.showToolboxForTab(initialTab, {
    toolId: "webconsole",
  });
  ok(true, "Toolbox successfully opened despite frozen tab in background");
  is(
    resumed,
    false,
    "The background tab is still frozen after opening devtools"
  );
  hangReport.terminateScript();
  await onHangCleared;
  is(resumed, true, "The background tab resumed its executions");
  await toolbox.closeToolbox();
});
