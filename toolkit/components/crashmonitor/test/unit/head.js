



var { XPCOMUtils } = ChromeUtils.importESModule(
  "resource://gre/modules/XPCOMUtils.sys.mjs"
);

var sessionCheckpointsPath;
var CrashMonitor;

const { TestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/TestUtils.sys.mjs"
);






function waitForCheckpoints(condition) {
  return TestUtils.waitForCondition(async () => {
    if (!(await IOUtils.exists(sessionCheckpointsPath))) {
      return false;
    }
    let checkpoints = await IOUtils.readJSON(sessionCheckpointsPath);
    return condition(checkpoints) && checkpoints;
  });
}




function run_test() {
  do_get_profile();
  sessionCheckpointsPath = PathUtils.join(
    PathUtils.profileDir,
    "sessionCheckpoints.json"
  );
  ({ CrashMonitor } = ChromeUtils.importESModule(
    "moz-src:///toolkit/components/crashmonitor/CrashMonitor.sys.mjs"
  ));
  run_next_test();
}
