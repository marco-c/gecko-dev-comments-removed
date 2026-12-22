


"use strict";

function snapshotRequests() {
  return Object.assign(
    { HitMemory: 0, HitDisk: 0, Miss: 0 },
    Glean.startupCache.requests.testGetValue()
  );
}

add_task(async function () {
  
  await SpecialPowers.pushPrefEnv({
    set: [["browser.newtab.preload", false]],
  });

  let previous;
  let delta;
  function startPhase() {
    previous = snapshotRequests();
  }
  function endPhase() {
    let current = snapshotRequests();
    delta = {};
    for (let label of Object.keys(current)) {
      delta[label] = current[label] - previous[label];
    }
  }

  Services.obs.notifyObservers(null, "startupcache-invalidate");
  startPhase();
  let newWin = await BrowserTestUtils.openNewBrowserWindow();
  endPhase();
  Assert.equal(delta.HitMemory, 0);
  Assert.equal(delta.HitDisk, 0);
  Assert.notEqual(delta.Miss, 0);
  await BrowserTestUtils.closeWindow(newWin);

  startPhase();
  newWin = await BrowserTestUtils.openNewBrowserWindow();
  endPhase();
  Assert.notEqual(delta.HitMemory, 0);
  Assert.equal(delta.HitDisk, 0);

  
  
  
  
  Assert.less(delta.Miss, 50);
  await BrowserTestUtils.closeWindow(newWin);

  Services.obs.notifyObservers(null, "startupcache-invalidate", "memoryOnly");
  startPhase();
  newWin = await BrowserTestUtils.openNewBrowserWindow();
  endPhase();
  Assert.less(delta.HitMemory, 50);
  Assert.notEqual(delta.HitDisk, 0);
  
  Assert.less(delta.Miss, 50);
  await BrowserTestUtils.closeWindow(newWin);
});
