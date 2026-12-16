















"use strict";

var { setTimeout } = ChromeUtils.importESModule(
  "resource://gre/modules/Timer.sys.mjs"
);

const { NodeHTTP2Server } = ChromeUtils.importESModule(
  "resource://testing-common/NodeServer.sys.mjs"
);

const override = Cc["@mozilla.org/network/native-dns-override;1"].getService(
  Ci.nsINativeDNSResolverOverride
);

const mockController = Cc[
  "@mozilla.org/network/mock-network-controller;1"
].getService(Ci.nsIMockNetworkLayerController);


const HOST = "alt2.example.com";
const LOCAL_IP = "10.0.0.2";
const UNREACHABLE_IP = "2001:db8::1";



const STALL_MS = 5000;
const MAX_ELAPSED_MS = 2000;

let server;
let serverPort;




function createStallingServer(delayMs) {
  let socket = Cc["@mozilla.org/network/server-socket;1"].createInstance(
    Ci.nsIServerSocket
  );
  socket.initIPv6(-1, true, -1);
  socket.asyncListen({
    onSocketAccepted(_server, transport) {
      
      setTimeout(() => transport.close(Cr.NS_ERROR_ABORT), delayMs);
    },
    onStopListening() {},
  });
  return socket;
}

add_setup(async function () {
  do_get_profile();

  let certdb = Cc["@mozilla.org/security/x509certdb;1"].getService(
    Ci.nsIX509CertDB
  );
  addCertFromFile(certdb, "http2-ca.pem", "CTu,u,u");

  Services.prefs.setBoolPref("network.http.http2.enabled", true);
  Services.prefs.setBoolPref("network.http.happy_eyeballs_enabled", true);
  Services.prefs.setBoolPref("network.dns.disableIPv6", false);
  
  
  
  Services.prefs.setIntPref("network.http.speculative-parallel-limit", 1);
  Services.prefs.setBoolPref("network.socket.attach_mock_network_layer", true);

  server = new NodeHTTP2Server();
  await server.start();
  await server.registerPathHandler("/local", (_req, resp) => {
    let body = "ok";
    resp.writeHead(200, {
      "Content-Type": "text/plain",
      "Content-Length": "" + body.length,
    });
    resp.end(body);
  });
  serverPort = server.port();

  registerCleanupFunction(async () => {
    Services.prefs.clearUserPref("network.http.http2.enabled");
    Services.prefs.clearUserPref("network.http.happy_eyeballs_enabled");
    Services.prefs.clearUserPref("network.dns.disableIPv6");
    Services.prefs.clearUserPref("network.http.speculative-parallel-limit");
    Services.prefs.clearUserPref("network.socket.attach_mock_network_layer");
    override.clearOverrides();
    mockController.clearNetAddrOverrides();
    await server.stop();
  });
});

function openChan(path) {
  let chan = NetUtil.newChannel({
    uri: `https://${HOST}:${serverPort}${path}`,
    loadUsingSystemPrincipal: true,
    contentPolicyType: Ci.nsIContentPolicy.TYPE_DOCUMENT,
  }).QueryInterface(Ci.nsIHttpChannel);
  chan.loadFlags = Ci.nsIChannel.LOAD_INITIAL_DOCUMENT_URI;

  return new Promise(resolve => {
    chan.asyncOpen({
      onStartRequest() {},
      onDataAvailable(req, stream, offset, count) {
        read_stream(stream, count);
      },
      onStopRequest(req) {
        let httpVersion = "";
        try {
          httpVersion = req.protocolVersion;
        } catch (e) {}
        resolve({ status: req.status, httpVersion });
      },
    });
  });
}

add_task(async function test_local_address_retry_after_claim_dual_stack() {
  Services.dns.clearCache(true);
  Services.obs.notifyObservers(null, "net:cancel-all-connections");

  let stallingServer = createStallingServer(STALL_MS);
  registerCleanupFunction(() => stallingServer.close());

  override.addIPOverride(HOST, LOCAL_IP);
  override.addIPOverride(HOST, UNREACHABLE_IP);
  
  
  
  
  mockController.addNetAddrOverride(
    mockController.createScriptableNetAddr(LOCAL_IP, serverPort),
    mockController.createScriptableNetAddr("127.0.0.1", serverPort)
  );
  mockController.addNetAddrOverride(
    mockController.createScriptableNetAddr(UNREACHABLE_IP, serverPort),
    mockController.createScriptableNetAddr("::1", stallingServer.port)
  );

  Services.io.speculativeConnect(
    Services.io.newURI(`https://${HOST}:${serverPort}/`),
    Services.scriptSecurityManager.getSystemPrincipal(),
    null,
    false
  );

  
  
  
  await new Promise(resolve => setTimeout(resolve, 500));

  let start = Date.now();
  let result = await Promise.race([
    openChan("/local"),
    new Promise(resolve =>
      
      setTimeout(() => resolve({ status: "TIMEOUT" }), 30000)
    ),
  ]);
  let elapsed = Date.now() - start;

  info(
    `status=${result.status} httpVersion=${result.httpVersion} elapsed=${elapsed}`
  );
  Assert.ok(
    Components.isSuccessCode(result.status),
    "request succeeds via the private IPv4 address"
  );
  Assert.equal(result.httpVersion, "h2", "connected over h2 to the local host");
  
  
  Assert.less(
    elapsed,
    MAX_ELAPSED_MS,
    "connects via the private IPv4 address without waiting for the " +
      "unreachable IPv6 one to fail"
  );
});
