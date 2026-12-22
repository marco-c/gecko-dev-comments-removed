



"use strict";



const {
  Method,
  NetworkError,
  NetworkTimeoutError,
  OhttpConfig,
  Request,
  ViaductError,
  clearOhttpChannels,
  configureOhttpChannel,
  sendOhttpRequest,
} = ChromeUtils.importESModule(
  "moz-src:///toolkit/components/uniffi-bindgen-gecko-js/components/generated/RustViaduct.sys.mjs"
);







async function sendTestRequest(url) {
  configureOhttpChannel(
    "viaduct-necko-errors",
    new OhttpConfig({
      relayUrl: "https://relay.example.com/",
      gatewayHost: url,
    })
  );
  return sendOhttpRequest(
    new Request({
      method: Method.GET,
      url: "https://example.com/",
      headers: new Map(),
      body: null,
    }),
    "viaduct-necko-errors"
  );
}

function createServerSocket() {
  let server = Cc["@mozilla.org/network/server-socket;1"].createInstance(
    Ci.nsIServerSocket
  );
  server.init(-1, true, -1);
  return server;
}

add_setup(() => {
  registerCleanupFunction(() => clearOhttpChannels());
});

add_task(async function test_connection_refused_is_network_error() {
  
  let server = createServerSocket();
  let port = server.port;
  server.close();

  await Assert.rejects(
    sendTestRequest(`localhost:${port}`),
    e => e instanceof NetworkError && e instanceof ViaductError,
    "A refused connection is reported as NetworkError"
  );
});

add_task(async function test_connection_closed_is_network_error() {
  
  let server = createServerSocket();
  server.asyncListen({
    onSocketAccepted(aServ, aTransport) {
      aTransport.close(Cr.NS_OK);
    },
    onStopListening() {},
  });

  try {
    await Assert.rejects(
      sendTestRequest(`localhost:${server.port}`),
      e => e instanceof NetworkError,
      "A connection closed by the server is reported as NetworkError"
    );
  } finally {
    server.close();
  }
});

add_task(async function test_unknown_host_is_network_error() {
  await Assert.rejects(
    sendTestRequest("does-not-exist.invalid"),
    e => e instanceof NetworkError,
    "An unresolvable host is reported as NetworkError"
  );
});

add_task(
  {
    
    
    
    
    skip_if: () => true,
  },
  async function test_stalled_server_is_network_timeout_error() {
    
    
    let server = createServerSocket();
    let connections = [];
    server.asyncListen({
      onSocketAccepted(aServ, aTransport) {
        connections.push(aTransport);
      },
      onStopListening() {},
    });

    
    
    let giveUp = new Promise((resolve, reject) =>
      do_timeout(20000, () => reject(new Error("Request never timed out")))
    );

    try {
      await Assert.rejects(
        Promise.race([sendTestRequest(`localhost:${server.port}`), giveUp]),
        e => e instanceof NetworkTimeoutError && e instanceof ViaductError,
        "A request that times out is reported as NetworkTimeoutError"
      );
    } finally {
      connections.forEach(c => c.close(Cr.NS_OK));
      server.close();
    }
  }
);











