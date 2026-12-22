


"use strict";

do_get_profile();

const gClientAuthDialogService = new MockClientAuthDialogService();

MockRegistrar.register(
  "@mozilla.org/security/ClientAuthDialogService;1",
  gClientAuthDialogService
);

add_task(async function run_test() {
  const certDB = Cc["@mozilla.org/security/x509certdb;1"].getService(
    Ci.nsIX509CertDB
  );
  const certFile = do_get_file("test_client_auth_ca_names/client-cert.p12");
  certDB.importPKCS12File(certFile, "password");
  gClientAuthDialogService.certificateNameToUse = "CN=Test Client Cert";

  await asyncStartTLSTestServer(
    "BadCertAndPinningServer",
    "test_client_auth_ca_names"
  );

  
  
  
  
  
  
  
  
  
  
  
  
  
  await asyncConnectTo("requireclientauth.example.com", PRErrorCodeSuccess);
});
