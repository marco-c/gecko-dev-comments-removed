


"use strict";







const CLIENT_CERT_FILE = "test_mldsa87/client-mldsa87.p12";

let gClientCert;
let gClientCertChosen = false;

const gClientAuthDialogService = {
  chooseCertificate(hostname, certArray, loadContext, caNames, callback) {
    let cert = certArray.find(c => c.dbKey == gClientCert.dbKey);
    gClientCertChosen = !!cert;
    callback.certificateChosen(cert ?? null, false);
  },
  QueryInterface: ChromeUtils.generateQI([Ci.nsIClientAuthDialogService]),
};

add_setup(async function () {
  do_get_profile();
  Services.fog.initializeFOG();
  Services.prefs.setBoolPref("security.tls.enable_mldsa", true);

  MockRegistrar.register(
    "@mozilla.org/security/ClientAuthDialogService;1",
    gClientAuthDialogService
  );

  let certDB = Cc["@mozilla.org/security/x509certdb;1"].getService(
    Ci.nsIX509CertDB
  );
  certDB.importPKCS12File(do_get_file(CLIENT_CERT_FILE), "password");
  gClientCert = await findCertByCommonName("ML-DSA-87 Client");
  Assert.ok(gClientCert, "should have imported the ML-DSA-87 client cert");

  await asyncStartTLSTestServer("BadCertAndPinningServer", "test_mldsa87");
});

add_task(async function test_mldsa87_server_certificate() {
  clearSessionCache();
  await asyncConnectTo("ee.example.com", PRErrorCodeSuccess);
  Assert.equal(
    Glean.tls.signatureScheme.get("tls1.3", "ML-DSA-87").testGetValue(),
    1,
    "server should have authenticated with ML-DSA-87"
  );
});

add_task(async function test_mldsa87_client_certificate() {
  clearSessionCache();
  await asyncConnectTo("requireclientauth.example.com", PRErrorCodeSuccess);
  Assert.ok(gClientCertChosen, "should have used the ML-DSA-87 client cert");
});
