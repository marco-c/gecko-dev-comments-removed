


"use strict";











const TOPIC = "quit-application-requested";

const BEFOREUNLOAD_URL =
  "https://example.com/browser/toolkit/components/startup/tests/browser/beforeunload.html";











function countRequests(aVeto) {
  let state = { count: 0, lastData: null };
  let observer = {
    observe(subject, topic, data) {
      is(topic, TOPIC, "Expected topic");
      state.count++;
      state.lastData = data;
      if (aVeto) {
        subject.QueryInterface(Ci.nsISupportsPRBool).data = true;
      }
    },
  };
  Services.obs.addObserver(observer, TOPIC);

  let stopped = false;
  state.stop = () => {
    if (!stopped) {
      stopped = true;
      Services.obs.removeObserver(observer, TOPIC);
    }
  };
  registerCleanupFunction(state.stop);
  return state;
}

function countVetoedRequests() {
  return countRequests(true);
}

function countAllowedRequests() {
  return countRequests(false);
}

add_task(async function test_attempt_quit_asks_once() {
  let seen = countVetoedRequests();

  Services.startup.quit(Ci.nsIAppStartup.eAttemptQuit);

  is(seen.count, 1, "quit() asked exactly once");
  ok(!Services.startup.shuttingDown, "The veto stopped the shutdown");

  seen.stop();
});

add_task(async function test_consider_quit_does_not_ask() {
  let seen = countVetoedRequests();

  
  
  Services.startup.quit(Ci.nsIAppStartup.eConsiderQuit);

  is(seen.count, 0, "eConsiderQuit did not ask");
  ok(!Services.startup.shuttingDown, "Still running");

  seen.stop();
});

add_task(async function test_a_refused_ask_does_not_silence_a_later_quit() {
  let seen = countVetoedRequests();

  ok(!Services.startup.canQuit(), "canQuit() reported the veto");
  is(seen.count, 1, "canQuit() asked once");

  
  Services.startup.quit(Ci.nsIAppStartup.eAttemptQuit);
  is(seen.count, 2, "quit() fired quit-application-requested again");
  ok(!Services.startup.shuttingDown, "Still running");

  seen.stop();
});

add_task(async function test_restart_reason_reaches_observers() {
  let seen = countVetoedRequests();

  Services.startup.quit(
    Ci.nsIAppStartup.eRestart | Ci.nsIAppStartup.eAttemptQuit
  );

  is(seen.count, 1, "Asked once");
  is(seen.lastData, "restart", "Observers can tell this is a restart");
  ok(!Services.startup.shuttingDown, "Still running");

  seen.stop();
});

add_task(async function test_closing_a_window_that_leaves_another_is_quiet() {
  let win = await BrowserTestUtils.openNewBrowserWindow();
  let seen = countVetoedRequests();

  
  
  await BrowserTestUtils.closeWindow(win);

  is(seen.count, 0, "Closing a window with a sibling asked nothing");

  seen.stop();
});

add_task(async function test_closing_a_non_browser_window_is_quiet() {
  let win = window.openDialog(
    "chrome://browser/content/places/places.xhtml",
    "",
    "chrome,all,dialog=no"
  );
  await BrowserTestUtils.waitForEvent(win, "load");

  let seen = countVetoedRequests();
  await BrowserTestUtils.closeWindow(win);

  is(
    seen.count,
    0,
    "Closing a non-browser window with a sibling asked nothing"
  );

  seen.stop();
});

add_task(async function test_the_quit_command_asks_once() {
  let win = await BrowserTestUtils.openNewBrowserWindow();
  let seen = countVetoedRequests();

  win.document.getElementById("cmd_quitApplication").doCommand();

  is(seen.count, 1, "The quit command asked exactly once");
  ok(!Services.startup.shuttingDown, "The veto stopped the shutdown");

  seen.stop();
  await BrowserTestUtils.closeWindow(win);
});

add_task(async function test_an_approved_ask_does_not_silence_a_later_quit() {
  
  
  
  

  let allowed = countAllowedRequests();
  ok(Services.startup.canQuit("restart"), "Approved");
  is(allowed.count, 1, "canQuit() asked once");
  is(allowed.lastData, "restart", "Reason passed through");
  allowed.stop();

  let quiet = countVetoedRequests();
  Services.startup.quit(Ci.nsIAppStartup.eAttemptQuit);
  is(quiet.count, 1, "The later quit asked for itself");
  ok(!Services.startup.shuttingDown, "Still running");

  quiet.stop();
});

add_task(async function test_can_quit_asks_during_a_beforeunload_prompt() {
  
  
  
  
  await SpecialPowers.pushPrefEnv({
    set: [["dom.require_user_interaction_for_beforeunload", false]],
  });

  
  let other = await BrowserTestUtils.openNewBrowserWindow();
  let tab = await BrowserTestUtils.openNewForegroundTab(
    gBrowser,
    BEFOREUNLOAD_URL
  );

  
  
  let seen = countAllowedRequests();
  let sawDialog = false;
  let askedDuringPrompt = null;

  waitForOnBeforeUnloadDialog(tab.linkedBrowser, (btnLeave, btnStay) => {
    sawDialog = true;
    let before = seen.count;
    Services.startup.canQuit();
    askedDuringPrompt = seen.count - before;
    
    btnStay.click();
  });

  Services.startup.quit(Ci.nsIAppStartup.eAttemptQuit);

  ok(sawDialog, "The beforeunload prompt opened during the quit attempt");
  is(askedDuringPrompt, 1, "canQuit() during the prompt asked for itself");
  ok(!Services.startup.shuttingDown, "Keeping the page stopped the shutdown");
  ok(!other.closed, "The sibling window is still open");

  seen.stop();
  BrowserTestUtils.removeTab(tab, { skipPermitUnload: true });
  await BrowserTestUtils.closeWindow(other);
  await SpecialPowers.popPrefEnv();
});
