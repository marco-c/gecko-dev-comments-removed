


"use strict";



add_task(async function testAutoconfigReloadButton() {
  Services.prefs.lockPref("signon.autologin.proxy");

  await openPreferencesViaOpenPreferencesAPI("sync", { leaveOpen: true });
  const connectionURL =
    "chrome://browser/content/preferences/dialogs/connection.xhtml";
  const dialog = await openAndLoadSubDialog(connectionURL);

  ok(
    !dialog.document.getElementById("networkProxyType").firstChild.disabled,
    "Connection options should not be disabled"
  );
  ok(
    dialog.document.getElementById("autologinProxy").disabled,
    "Proxy autologin should be disabled"
  );

  dialog.close();
  Services.prefs.unlockPref("signon.autologin.proxy");
  gBrowser.removeCurrentTab();
});
