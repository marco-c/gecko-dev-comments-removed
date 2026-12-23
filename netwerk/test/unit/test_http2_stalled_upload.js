








"use strict";

const { NodeHTTP2Server } = ChromeUtils.importESModule(
  "resource://testing-common/NodeServer.sys.mjs"
);
const { setTimeout } = ChromeUtils.importESModule(
  "resource://gre/modules/Timer.sys.mjs"
);

const { TestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/TestUtils.sys.mjs"
);

const mockController = Cc[
  "@mozilla.org/network/mock-network-controller;1"
].getService(Ci.nsIMockNetworkLayerController);




const BODY_SIZE = 60000;

let server;

add_setup(async function () {
  Services.prefs.setBoolPref("network.socket.attach_mock_network_layer", true);
  Services.prefs.setIntPref("network.http.speculative-parallel-limit", 0);

  server = new NodeHTTP2Server();
  await server.start();
  registerCleanupFunction(async () => {
    Services.prefs.clearUserPref("network.socket.attach_mock_network_layer");
    Services.prefs.clearUserPref("network.http.speculative-parallel-limit");
    mockController.clearPausedTCPWrite();
    await server.stop();
  });

  await server.registerPathHandler("/", (req, res) => {
    res.end("ok");
  });
  await server.registerPathHandler("/upload", (req, res) => {
    global.uploadsStarted = (global.uploadsStarted || 0) + 1;
    let received = 0;
    req.on("data", chunk => {
      received += chunk.length;
    });
    req.on("end", () => res.end(`${received}`));
  });
});

function makeChannel(path) {
  return NetUtil.newChannel({
    uri: `https://localhost:${server.port()}${path}`,
    loadUsingSystemPrincipal: true,
  }).QueryInterface(Ci.nsIHttpChannel);
}

function makeUploadChannel() {
  let chan = makeChannel("/upload");
  let stream = Cc["@mozilla.org/io/string-input-stream;1"].createInstance(
    Ci.nsIStringInputStream
  );
  stream.setByteStringData("x".repeat(BODY_SIZE));
  chan
    .QueryInterface(Ci.nsIUploadChannel)
    .setUploadStream(stream, "text/plain", BODY_SIZE);
  chan.requestMethod = "PUT";
  return chan;
}

function openChannel(chan) {
  return new Promise(resolve => {
    chan.asyncOpen(
      new SimpleChannelListener((req, buffer) =>
        resolve({ status: req.status, buffer })
      )
    );
  });
}


function waitForUploadProgress(chan) {
  return new Promise(resolve => {
    chan.notificationCallbacks = {
      QueryInterface: ChromeUtils.generateQI([
        "nsIInterfaceRequestor",
        "nsIProgressEventSink",
      ]),
      getInterface(iid) {
        return this.QueryInterface(iid);
      },
      onProgress(request, progress) {
        if (progress > 10000) {
          resolve();
        }
      },
      onStatus() {},
    };
  });
}

function pauseWrites() {
  for (let host of ["127.0.0.1", "::1"]) {
    mockController.pauseTCPWrite(
      mockController.createScriptableNetAddr(host, server.port())
    );
  }
}

function setStreamWindow(size, { waitForAck }) {
  return server.execute(`new Promise(resolve => {
    for (let session of global.sessions) {
      session.settings({ initialWindowSize: ${size} }, () => resolve(true));
    }
    if (!${waitForAck}) {
      resolve(true);
    }
  })`);
}

let uploadCount = 0;

async function stalledUpload({ withSecondRequest }) {
  
  let { status, buffer } = await openChannel(makeChannel("/"));
  Assert.equal(status, Cr.NS_OK);
  Assert.equal(buffer, "ok");

  
  await setStreamWindow(0, { waitForAck: true });

  let uploadChannel = makeUploadChannel();
  let bodyTaken = waitForUploadProgress(uploadChannel);
  let upload = openChannel(uploadChannel);
  uploadCount++;
  await TestUtils.waitForCondition(
    async () =>
      (await server.execute(`global.uploadsStarted || 0`)) == uploadCount,
    "the server got the request headers"
  );

  
  
  
  pauseWrites();
  await setStreamWindow(1024 * 1024, { waitForAck: false });
  await bodyTaken;

  let second = withSecondRequest ? openChannel(makeChannel("/?second")) : null;

  
  
  
  await new Promise(resolve => setTimeout(resolve, 500));
  mockController.clearPausedTCPWrite();

  ({ status, buffer } = await upload);
  Assert.equal(status, Cr.NS_OK, "the upload succeeded");
  Assert.equal(buffer, `${BODY_SIZE}`, "the server got the whole body");

  if (second) {
    ({ status, buffer } = await second);
    Assert.equal(status, Cr.NS_OK, "the second request succeeded");
    Assert.equal(buffer, "ok");
  }

  Assert.equal(await server.sessionCount(), 1, "a single session was used");
}

add_task(async function test_stalled_upload_alone() {
  await stalledUpload({ withSecondRequest: false });
});

add_task(async function test_stalled_upload_with_second_request() {
  await stalledUpload({ withSecondRequest: true });
});
