


"use strict";




function stubQuit(aboutDialog) {
  let quitModes = [];
  let attemptingQuit = false;
  let startup = new Proxy(
    {},
    {
      get(target, prop) {
        if (prop == "quit") {
          return mode => {
            quitModes.push(mode);
            attemptingQuit = true;
          };
        }
        if (prop == "attemptingQuit") {
          return attemptingQuit;
        }
        let value = Services.startup[prop];
        return typeof value == "function"
          ? value.bind(Services.startup)
          : value;
      },
    }
  );
  aboutDialog.Services = new Proxy(
    {},
    {
      get(target, prop) {
        return prop == "startup" ? startup : Services[prop];
      },
    }
  );
  return quitModes;
}



add_task(async function aboutDialog_backgroundCheck_downloaded_restart() {
  let quitModes;
  let params = { backgroundUpdate: true, waitForUpdateState: STATE_PENDING };
  await runAboutDialogUpdateTest(params, [
    async function installQuitStub(aboutDialog) {
      quitModes = stubQuit(aboutDialog);
    },
    {
      panelId: "apply",
      checkActiveUpdate: { state: STATE_PENDING },
      continueFile: null,
      forceApply: true,
    },
    async function checkPanelAfterQuit(aboutDialog) {
      Assert.deepEqual(
        quitModes,
        [
          Ci.nsIAppStartup.eAttemptQuit |
            Ci.nsIAppStartup.eRestart |
            Ci.nsIAppStartup.eSkipQuitRequest,
        ],
        "Restart to Update should call quit once to restart"
      );
      is(
        aboutDialog.gAppUpdater.selectedPanel.id,
        "restarting",
        "The restarting panel should still be displayed"
      );
    },
  ]);
});
