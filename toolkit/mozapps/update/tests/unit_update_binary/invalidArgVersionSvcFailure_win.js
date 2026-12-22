




async function run_test() {
  if (!setupTestCommon()) {
    return;
  }
  gTestFiles = gTestFilesCompleteSuccess;
  gTestDirs = gTestDirsCompleteSuccess;
  setTestFilesAndDirsForFailure();
  await setupUpdaterTest(FILE_COMPLETE_MAR, false);
  copyFileToTestAppDir(FILE_MAINTENANCE_SERVICE_BIN, DIR_MACOS);
  copyFileToTestAppDir(FILE_MAINTENANCE_SERVICE_INSTALLER_BIN, DIR_MACOS);
  gUpdateBin = _copyTestUpdaterToBinDir();

  let patchDir = getUpdateDirFile(DIR_PATCH).path;
  let applyDir = getApplyDirFile().path;
  
  
  
  
  for (let args of [
    [patchDir, applyDir, "0"],
    [patchDir, applyDir, applyDir, "0"],
  ]) {
    let exitValue = runTestHelperSync([
      "launch-service",
      gUpdateBin.path,
      ...args,
    ]);
    Assert.equal(exitValue, 0, "the helper process exit value should be 0");
    Assert.equal(
      readSecureStatusFile(),
      STATE_FAILED_SERVICE_INVALID_ARG_VERSION_ERROR,
      "the secure update status" + MSG_SHOULD_EQUAL
    );
  }
  checkFilesAfterUpdateFailure(getApplyDirFile);
  await waitForFilesInUse();
}
