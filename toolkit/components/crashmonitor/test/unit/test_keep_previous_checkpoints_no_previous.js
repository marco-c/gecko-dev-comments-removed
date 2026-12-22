






add_task(async function test_keep_previous_checkpoints_no_previous() {
  CrashMonitor.init();
  CrashMonitor.keepPreviousCheckpoints({
    mark: "test-run",
    until: "test-until",
  });
  Services.obs.notifyObservers(null, "final-ui-startup");
  Services.startup.advanceShutdownPhase(
    Services.startup.SHUTDOWN_PHASE_APPSHUTDOWNCONFIRMED
  );

  await CrashMonitor.previousCheckpoints;
  Assert.ok(!(await IOUtils.exists(sessionCheckpointsPath)));
});
