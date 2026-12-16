






















"use strict";



Services.prefs.setBoolPref(
  "toolkit.telemetry.testing.overrideProductsCheck",
  true
);

do_get_profile(); 
const certdb = Cc["@mozilla.org/security/x509certdb;1"].getService(
  Ci.nsIX509CertDB
);

function clearOverride(host) {
  let certOverrideService = Cc[
    "@mozilla.org/security/certoverride;1"
  ].getService(Ci.nsICertOverrideService);
  certOverrideService.clearValidityOverride(host, gTLSServerPort, {});
}

async function test_strict() {
  
  
  
  Services.prefs.setIntPref("security.cert_pinning.enforcement_level", 2);

  
  
  await preventedCertOverrideTest(
    "unknownissuer.include-subdomains.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.include-subdomains.pinning.example.com");

  
  await asyncConnectTo(
    "bad.include-subdomains.pinning.example.com",
    MOZILLA_PKIX_ERROR_KEY_PINNING_FAILURE
  );

  
  await asyncConnectTo(
    "bad.include-subdomains.pinning.example.com.",
    MOZILLA_PKIX_ERROR_KEY_PINNING_FAILURE
  );
  
  await asyncConnectTo(
    "bad.include-subdomains.pinning.example.com..",
    MOZILLA_PKIX_ERROR_KEY_PINNING_FAILURE
  );

  
  await asyncConnectTo(
    "include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "good.include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );

  
  
  await asyncConnectTo(
    "sub.exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );

  
  
  
  
  await asyncConnectTo("test-mode.pinning.example.com", PRErrorCodeSuccess);
  
  await certOverrideTest(
    "unknownissuer.test-mode.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.test-mode.pinning.example.com");
}

async function test_mitm() {
  
  
  Services.prefs.setIntPref("security.cert_pinning.enforcement_level", 1);

  await asyncConnectTo(
    "include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "good.include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );

  
  
  
  
  await preventedCertOverrideTest(
    "unknownissuer.include-subdomains.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.include-subdomains.pinning.example.com");

  
  
  await asyncConnectTo(
    "bad.include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );

  await asyncConnectTo(
    "exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "sub.exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo("test-mode.pinning.example.com", PRErrorCodeSuccess);
  await certOverrideTest(
    "unknownissuer.test-mode.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.test-mode.pinning.example.com");
}

async function test_disabled() {
  
  Services.prefs.setIntPref("security.cert_pinning.enforcement_level", 0);

  await asyncConnectTo(
    "include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "good.include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "bad.include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "sub.exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo("test-mode.pinning.example.com", PRErrorCodeSuccess);

  await certOverrideTest(
    "unknownissuer.include-subdomains.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.include-subdomains.pinning.example.com");
  await certOverrideTest(
    "unknownissuer.test-mode.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.test-mode.pinning.example.com");
}

async function test_enforce_test_mode() {
  
  Services.prefs.setIntPref("security.cert_pinning.enforcement_level", 3);

  
  
  await preventedCertOverrideTest(
    "unknownissuer.include-subdomains.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.include-subdomains.pinning.example.com");

  
  await asyncConnectTo(
    "bad.include-subdomains.pinning.example.com",
    MOZILLA_PKIX_ERROR_KEY_PINNING_FAILURE
  );

  
  await asyncConnectTo(
    "include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "good.include-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );
  await asyncConnectTo(
    "exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );

  
  
  await asyncConnectTo(
    "sub.exclude-subdomains.pinning.example.com",
    PRErrorCodeSuccess
  );

  
  
  
  
  await asyncConnectTo(
    "test-mode.pinning.example.com",
    MOZILLA_PKIX_ERROR_KEY_PINNING_FAILURE
  );
  
  
  await preventedCertOverrideTest(
    "unknownissuer.test-mode.pinning.example.com",
    SEC_ERROR_UNKNOWN_ISSUER
  );
  clearOverride("unknownissuer.test-mode.pinning.example.com");
}

function check_pinning_telemetry() {
  let prod_histogram = Glean.certPinning.results.testGetValue();
  let test_histogram = Glean.certPinning.testResults.testGetValue();
  
  
  equal(
    prod_histogram.false,
    4,
    "Actual and expected prod (non-Mozilla) failure count should match"
  );
  equal(
    prod_histogram.true,
    6,
    "Actual and expected prod (non-Mozilla) success count should match"
  );
  equal(
    test_histogram.false,
    2,
    "Actual and expected test (non-Mozilla) failure count should match"
  );
  equal(
    test_histogram.true || 0,
    0,
    "Actual and expected test (non-Mozilla) success count should match"
  );

  let certChainSignatureTelemetry =
    Glean.tls.certChainSignatureRsaPkcs1.testGetValue();
  equal(
    certChainSignatureTelemetry.denominator,
    21,
    "should have expected number of total cert chains"
  );
  equal(
    certChainSignatureTelemetry.numerator,
    21,
    "should have expected number of cert chains using RSA-PKCS#1v1.5 (numerator)"
  );
}

add_task(async function run_test() {
  Services.fog.initializeFOG();
  Services.fog.testResetFOG();

  await asyncStartTLSTestServer("BadCertAndPinningServer", "bad_certs", true);

  
  addCertFromFile(certdb, "bad_certs/other-test-ca.pem", "CTu,u,u");

  await test_strict();
  await test_mitm();
  await test_disabled();
  await test_enforce_test_mode();

  check_pinning_telemetry();
});
