


"use strict";




const shutdownObserver = {
  obs: Services.obs,
  browser: null,
  observe() {
    this.obs.removeObserver(this, "xpcom-shutdown");
    if (!this.browser) {
      return;
    }
    
    void this.browser.document.defaultView.windowGlobalChild.parentActor;
    this.browser.close();
  },
};
shutdownObserver.obs.addObserver(shutdownObserver, "xpcom-shutdown");

add_task(function test_parent_actor_before_shutdown() {
  shutdownObserver.browser = Services.appShell.createWindowlessBrowser(true);
  ok(
    shutdownObserver.browser.document.defaultView.windowGlobalChild.parentActor,
    "An in-process child reaches its parent actor"
  );
});
