

"use strict";




do_get_profile();

var gPrompt = {
  QueryInterface: ChromeUtils.generateQI(["nsIPrompt"]),

  promptPassword(_dialogTitle, _text, password, _checkMsg) {
    
    password.value = "";
    return true;
  },
};

var gWindowWatcher = installWindowWatcherForProtectedAuth(gPrompt);


const gClientAuthDialogService = new MockClientAuthDialogService();

MockRegistrar.register(
  "@mozilla.org/security/ClientAuthDialogService;1",
  gClientAuthDialogService
);

add_task(async function run_test() {
  let libraryFile = Services.dirsvc.get("CurWorkD", Ci.nsIFile);
  libraryFile.append("pkcs11testmodule");
  libraryFile.append(ctypes.libraryName("pkcs11testmodule"));
  await loadPKCS11Module(libraryFile, "PKCS11 Test Module", false);

  Services.prefs.setCharPref(
    "network.dns.localDomains",
    "requireclientauth.example.com"
  );

  await asyncStartTLSTestServer("BadCertAndPinningServer", "bad_certs");
  gClientAuthDialogService.certificateNameToUse = "CN=client cert rsa";
  await asyncConnectTo("requireclientauth.example.com", PRErrorCodeSuccess);
  equal(
    gWindowWatcher.protectedAuthPromptsSeen,
    1,
    "should have seen one protected auth prompt"
  );

  gClientAuthDialogService.certificateNameToUse = "CN=client cert ecdsa";
  await asyncConnectTo("requireclientauth.example.com", PRErrorCodeSuccess);
  equal(
    gWindowWatcher.protectedAuthPromptsSeen,
    1,
    "should have still seen only one protected auth prompt"
  );
});
