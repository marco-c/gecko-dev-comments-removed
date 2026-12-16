















"use strict";

const TEST_URI =
  "data:text/html;charset=utf8,<!DOCTYPE html>Web Console CSP report only test";
const TEST_VIOLATION =
  "http://example.com/browser/devtools/client/webconsole/" +
  "test/browser/test-cspro.html";

const l10n = new Localization(["dom/csp.ftl"], true);
const CSP_VIOLATION_MSG = l10n.formatValueSync("csp-generic-violation", {
  directive: "img-src 'self'",
  source: "http://some.example.com/cspro.png",
  effectiveDirective: "img-src",
});
const CSP_REPORT_MSG = l10n.formatValueSync(
  "csp-report-only-script-violation",
  {
    directive: "script-src 'self'",
    source: "http://some.example.com/cspro.js",
    effectiveDirective: "script-src-elem",
  }
);

add_task(async function () {
  const hud = await openNewTabAndConsole(TEST_URI);

  const onCspViolationMessage = waitForMessageByType(
    hud,
    CSP_VIOLATION_MSG,
    ".error"
  );
  const onCspReportMessage = waitForMessageByType(
    hud,
    CSP_REPORT_MSG,
    ".error"
  );

  info("Load a page with CSP warnings.");
  await navigateTo(TEST_VIOLATION);

  await onCspViolationMessage;
  await onCspReportMessage;
  ok(
    true,
    "Confirmed that CSP and CSP-Report-Only log different messages to console"
  );

  await clearOutput(hud);
});
