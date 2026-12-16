



"use strict";








const { NodeHTTP2Server } = ChromeUtils.importESModule(
  "resource://testing-common/NodeServer.sys.mjs"
);

var { setTimeout } = ChromeUtils.importESModule(
  "resource://gre/modules/Timer.sys.mjs"
);

let trrServer;
let h2Server;




const HOST = "alt1.example.com";
const TRR_HOST = "foo.example.com";


const HINT_HOST = "alt2.example.com";

add_setup(async function () {
  let certdb = Cc["@mozilla.org/security/x509certdb;1"].getService(
    Ci.nsIX509CertDB
  );
  addCertFromFile(certdb, "http2-ca.pem", "CTu,u,u");

  Services.prefs.setBoolPref("network.http.happy_eyeballs_enabled", true);
  
  
  Services.prefs.setIntPref("network.http.speculative-parallel-limit", 0);

  trrServer = new TRRServer();
  await trrServer.start();
  trr_test_setup();
  Services.prefs.setIntPref("network.trr.mode", 3);
  Services.prefs.setCharPref(
    "network.trr.uri",
    `https://${TRR_HOST}:${trrServer.port()}/dns-query`
  );

  h2Server = new NodeHTTP2Server();
  await h2Server.start();
  await h2Server.registerPathHandler("/", (_req, resp) => {
    resp.writeHead(200, { "Content-Type": "text/plain" });
    resp.end("ok");
  });

  registerCleanupFunction(async () => {
    Services.prefs.clearUserPref("network.http.happy_eyeballs_enabled");
    Services.prefs.clearUserPref("network.http.speculative-parallel-limit");
    Services.prefs.clearUserPref("network.dns.disableIPv6");
    trr_clear_prefs();
    if (trrServer) {
      await trrServer.stop();
    }
    if (h2Server) {
      await h2Server.stop();
    }
  });
});

async function resetState() {
  Services.obs.notifyObservers(null, "net:cancel-all-connections");
  let nssComponent = Cc["@mozilla.org/network/ssl-tokens-cache;1"].getService(
    Ci.nsISSLTokensCache
  );
  await nssComponent.asyncClearSSLExternalAndInternalSessionCache();
  Services.dns.clearCache(true);
  
  await new Promise(resolve => setTimeout(resolve, 1000));
  
  await trrServer.execute("global.dns_query_counts = {}");
}

async function registerAnswers(aOpts = {}) {
  await trrServer.registerDoHAnswers(HOST, "A", {
    answers: [
      { name: HOST, ttl: 55, type: "A", flush: false, data: "127.0.0.1" },
    ],
    delay: aOpts.aDelay,
  });
  if (!aOpts.noAAAA) {
    await trrServer.registerDoHAnswers(HOST, "AAAA", {
      answers: [
        { name: HOST, ttl: 55, type: "AAAA", flush: false, data: "::1" },
      ],
      delay: aOpts.aaaaDelay,
    });
  }
}

async function openChannel(host = HOST) {
  let chan = NetUtil.newChannel({
    uri: `https://${host}:${h2Server.port()}/`,
    loadUsingSystemPrincipal: true,
    contentPolicyType: Ci.nsIContentPolicy.TYPE_DOCUMENT,
  }).QueryInterface(Ci.nsIHttpChannel);
  chan.loadFlags = Ci.nsIChannel.LOAD_INITIAL_DOCUMENT_URI;

  let status = await new Promise(resolve => {
    chan.asyncOpen(
      new ChannelListener(
        (req, _buf) => resolve(req.status),
        null,
        CL_ALLOW_UNKNOWN_CL
      )
    );
  });
  return { chan, status };
}




function canConnectOverIPv6(aPort) {
  return h2Server.execute(`
    new Promise(resolve => {
      let socket = require("net").connect(${aPort}, "::1");
      socket.once("connect", () => {
        socket.destroy();
        resolve(true);
      });
      socket.once("error", () => resolve(false));
    })
  `);
}




add_task(async function test_ipv6_disabled_ignores_ipv6_hint() {
  if (!(await canConnectOverIPv6(h2Server.port()))) {
    info("The test server is not reachable on ::1, nothing to check");
    return;
  }

  Services.prefs.setBoolPref("network.dns.disableIPv6", true);
  try {
    await trrServer.registerDoHAnswers(HINT_HOST, "A", {
      answers: [
        {
          name: HINT_HOST,
          ttl: 55,
          type: "A",
          flush: false,
          data: "127.0.0.1",
        },
      ],
      delay: 1000,
    });
    await trrServer.registerDoHAnswers(HINT_HOST, "AAAA", {
      answers: [
        { name: HINT_HOST, ttl: 55, type: "AAAA", flush: false, data: "::1" },
      ],
      delay: 1000,
    });
    let httpsName = `_${h2Server.port()}._https.${HINT_HOST}`;
    await trrServer.registerDoHAnswers(httpsName, "HTTPS", {
      answers: [
        {
          name: httpsName,
          ttl: 55,
          type: "HTTPS",
          flush: false,
          data: {
            priority: 1,
            name: HINT_HOST,
            values: [
              { key: "alpn", value: ["h2"] },
              { key: "ipv4hint", value: ["127.0.0.1"] },
              { key: "ipv6hint", value: ["::1"] },
            ],
          },
        },
      ],
    });

    let { chan, status } = await openChannel(HINT_HOST);
    Assert.equal(status, Cr.NS_OK, "request should succeed");
    Assert.equal(
      chan.QueryInterface(Ci.nsIHttpChannelInternal).remoteAddress,
      "127.0.0.1",
      "the IPv6 hint should not be used when IPv6 is disabled"
    );
  } finally {
    Services.prefs.clearUserPref("network.dns.disableIPv6");
  }
});



add_task(async function test_he_reuses_prefetch() {
  await resetState();
  await registerAnswers();

  let { chan, status } = await openChannel();
  Assert.equal(status, Cr.NS_OK, "request should succeed");
  Assert.equal(
    chan.QueryInterface(Ci.nsIHttpChannel).responseStatus,
    200,
    "response status should be 200"
  );

  Assert.equal(
    await trrServer.requestCount(HOST, "A"),
    1,
    "HE coalesced onto the prefetch: only one A query reached the server"
  );
  Assert.equal(
    await trrServer.requestCount(HOST, "AAAA"),
    1,
    "HE coalesced onto the prefetch: only one AAAA query reached the server"
  );
});



add_task(async function test_early_start_preserved_with_slow_ipv6() {
  await resetState();
  await registerAnswers({ aaaaDelay: 2000 });

  let { chan, status } = await openChannel();
  Assert.equal(status, Cr.NS_OK, "request should succeed via the ready family");

  let internal = chan.QueryInterface(Ci.nsIHttpChannelInternal);
  Assert.equal(
    internal.remoteAddress,
    "127.0.0.1",
    "should connect over IPv4 without waiting for the delayed IPv6 lookup"
  );

  Assert.equal(
    await trrServer.requestCount(HOST, "A"),
    1,
    "only one A query reached the server"
  );
  Assert.equal(
    await trrServer.requestCount(HOST, "AAAA"),
    1,
    "only one AAAA query reached the server (counted on receipt)"
  );
});



add_task(async function test_ipv6_disabled_skips_aaaa() {
  Services.prefs.setBoolPref("network.dns.disableIPv6", true);
  await resetState();
  await registerAnswers({ noAAAA: true });

  let { status } = await openChannel();
  Assert.equal(status, Cr.NS_OK, "request should succeed");

  Assert.equal(
    await trrServer.requestCount(HOST, "AAAA"),
    0,
    "no AAAA query should be sent when IPv6 is disabled"
  );
  Assert.equal(
    await trrServer.requestCount(HOST, "A"),
    1,
    "only one A query reached the server"
  );

  Services.prefs.clearUserPref("network.dns.disableIPv6");
});




add_task(async function test_non_he_path_unaffected() {
  Services.prefs.setBoolPref("network.http.happy_eyeballs_enabled", false);
  await resetState();
  await registerAnswers();

  let { status } = await openChannel();
  Assert.equal(status, Cr.NS_OK, "request should succeed on the non-HE path");

  Services.prefs.setBoolPref("network.http.happy_eyeballs_enabled", true);
});
