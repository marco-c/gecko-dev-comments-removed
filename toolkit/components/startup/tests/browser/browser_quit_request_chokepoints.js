


"use strict";











const TOPIC = "quit-application-requested";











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
