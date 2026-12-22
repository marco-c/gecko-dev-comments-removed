


"use strict";











const perfMetadata = {
  owner: "GenAI Team",
  name: "browser_memories_sessions_perf.js",
  description:
    "Sessionization runtime and approximate parent-process JS heap growth",
  options: {
    default: {
      perfherder: true,
      perfherder_metrics: [
        { name: "sessionization-runtime", unit: "ms", shouldAlert: false },
        { name: "sessionization-major-gcs", unit: "count", shouldAlert: false },
        {
          name: "sessionization-allocated-growth",
          unit: "bytes",
          shouldAlert: false,
        },
      ],
      manifest: "perftest.toml",
      manifest_flavor: "browser-chrome",
      try_platform: ["linux", "mac", "win"],
    },
  },
};

const { buildSessions } = ChromeUtils.importESModule(
  "moz-src:///browser/components/aiwindow/models/memories/MemoriesSessions.sys.mjs"
);
const { gcparam } = Cu.getJSTestingFunctions();

const ITERATIONS = 10;
const WORKLOAD_SIZES = [300, 3000, 10000];
const CALIBRATION_BYTES = 16 * 1024 * 1024;





function makeInputs(count) {
  const history = [];
  const chats = [];
  for (let i = 0; i < count; i++) {
    const timestamp = 1700000000000 + i * 1000;
    const id = String(i).padStart(5, "0");
    if (i % 10 === 9) {
      chats.push({
        convId: `conversation-${id}`,
        createdDate: timestamp,
        role: "user",
        content: `Synthetic message ${id}: ${"text ".repeat(20)}`,
      });
    } else {
      history.push({
        source: "history",
        visitDateMicros: timestamp * 1000,
        urlHash: i,
        url: `https://example.com/page-${id}`,
        domain: "example.com",
        title: `Synthetic page ${id}`,
        totalViewTimeMs: 1000,
      });
    }
  }
  return { history, chats };
}





function checkSessions(inputs, sessions) {
  let visits = 0;
  let messages = 0;
  let previousEnd = -Infinity;
  for (const session of sessions) {
    Assert.ok(Number.isFinite(session.session_id), "Finite session identity");
    Assert.greaterOrEqual(
      session.session_start_ms,
      previousEnd,
      "Sessions are ordered"
    );
    Assert.greaterOrEqual(
      session.session_end_ms,
      session.session_start_ms,
      "Valid interval"
    );
    Assert.equal(session.search_count, 0, "No synthetic searches");
    Assert.equal(
      session.chats.length,
      session.chat_count,
      "Messages are retained"
    );
    visits += session.visit_count;
    messages += session.chat_count;
    previousEnd = session.session_end_ms;
  }
  Assert.equal(visits, inputs.history.length, "All visits are processed");
  Assert.equal(messages, inputs.chats.length, "All messages are processed");
}





function repeat(measure) {
  return Array.from({ length: ITERATIONS }, measure);
}





function measureRuntime(inputs) {
  Cu.forceGC();
  const majorGCsBefore = gcparam("majorGCNumber");
  const start = ChromeUtils.now();
  const sessions = buildSessions(inputs.history, inputs.chats);
  const duration = ChromeUtils.now() - start;
  const majorGCs = gcparam("majorGCNumber") - majorGCsBefore;
  checkSessions(inputs, sessions);
  return { duration, majorGCs };
}






function allocateCalibration() {
  const chunks = [];
  for (let i = 0; i < CALIBRATION_BYTES / 8192; i++) {
    chunks.push(new Array(1024).fill(i));
  }
  return chunks;
}




function allocatedBytes() {
  const { gcBytes, mallocBytes } = performance.mozMemory.gc;
  return gcBytes + mallocBytes;
}





function measureMemory(run) {
  Cu.forceGC();
  Cu.forceCC();
  Cu.forceGC();
  const majorGCs = gcparam("majorGCNumber");
  const before = allocatedBytes();
  const result = run();
  const growth = allocatedBytes() - before;
  Assert.equal(
    gcparam("majorGCNumber"),
    majorGCs,
    "No major GC during the call, which would hide its garbage"
  );
  return { growth, result };
}





function measureSessionsMemory(inputs) {
  const { growth, result } = measureMemory(() =>
    buildSessions(inputs.history, inputs.chats)
  );
  checkSessions(inputs, result);
  return growth;
}

add_task(function test_sessionization_perf() {
  const workloads = WORKLOAD_SIZES.map(size => ({
    name: `events-${size}`,
    inputs: makeInputs(size),
  }));
  const warmup = makeInputs(Math.max(...WORKLOAD_SIZES));
  const metrics = [];

  
  measureRuntime(warmup);
  for (const { name, inputs } of workloads) {
    const runs = repeat(() => measureRuntime(inputs));
    metrics.push(
      {
        name: `sessionization-runtime-${name}`,
        values: runs.map(run => run.duration),
        unit: "ms",
        shouldAlert: false,
      },
      {
        name: `sessionization-major-gcs-${name}`,
        values: runs.map(run => run.majorGCs),
        unit: "count",
        shouldAlert: false,
      }
    );
  }

  
  const nurseryEnabled = gcparam("nurseryEnabled");
  registerCleanupFunction(() => gcparam("nurseryEnabled", nurseryEnabled));
  gcparam("nurseryEnabled", 0);
  measureSessionsMemory(warmup);

  const calibration = repeat(() => measureMemory(allocateCalibration).growth);
  info(
    `calibration of ${CALIBRATION_BYTES} bytes: ${JSON.stringify(calibration)}`
  );
  for (const growth of calibration) {
    Assert.greaterOrEqual(
      growth,
      CALIBRATION_BYTES,
      "Memory growth includes a known allocation"
    );
  }

  for (const { name, inputs } of workloads) {
    metrics.push({
      name: `sessionization-allocated-growth-${name}`,
      values: repeat(() => measureSessionsMemory(inputs)),
      unit: "bytes",
      shouldAlert: false,
    });
  }
  info(`perfMetrics | ${JSON.stringify(metrics)}`);
});
