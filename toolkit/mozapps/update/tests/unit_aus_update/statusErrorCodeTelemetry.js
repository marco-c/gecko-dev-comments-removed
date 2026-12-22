














const { AUSTLMY, STATUS_ERROR_CODE_NAMES } = ChromeUtils.importESModule(
  "resource://gre/modules/UpdateTelemetry.sys.mjs"
);

add_setup(async function setup() {
  setupTestCommon();

  
  do_get_profile();
  Services.fog.initializeFOG();
});










async function runPostUpdateProcessing(patchType, status) {
  Services.fog.testResetFOG();

  const patches = getLocalPatchString({
    type: patchType,
    state: STATE_PENDING,
  });
  writeUpdatesToXMLFile(
    getLocalUpdatesXMLString(
      getLocalUpdateString({ appVersion: "2" }, patches)
    ),
    true
  );
  writeFile(getUpdateDirFile(FILE_UPDATE_MAR, DIR_PATCH), "test mar contents");
  writeStatusFile(status);

  await reloadUpdateManagerData();
  await testPostUpdateProcessing();
}








function summarize(metric) {
  const value = metric.testGetValue();
  if (!value) {
    return { count: 0, sum: 0 };
  }
  let count = 0;
  for (const bucketCount of Object.values(value.values)) {
    count += bucketCount;
  }
  return { count, sum: Number(value.sum) };
}

add_task(async function testPartialStatusErrorCodeRecorded() {
  await runPostUpdateProcessing("partial", STATE_FAILED_READ_ERROR);

  Assert.deepEqual(
    summarize(Glean.update.statusErrorCodePartialStartup),
    { count: 1, sum: READ_ERROR },
    "the updater's error code should be recorded for a partial patch"
  );
  Assert.deepEqual(
    summarize(Glean.update.statusErrorCodeCompleteStartup),
    { count: 0, sum: 0 },
    "the complete patch metric should not be touched"
  );
  Assert.equal(
    Glean.update.statusErrorCode
      .get("partial_startup", "READ_ERROR")
      .testGetValue(),
    1,
    "the updater's error code should be recorded by name for a partial patch"
  );
  Assert.equal(
    Glean.update.statusErrorCode
      .get("complete_startup", "READ_ERROR")
      .testGetValue(),
    null,
    "the complete patch key should not be touched"
  );
});

add_task(async function testCompleteStatusErrorCodeRecorded() {
  await runPostUpdateProcessing("complete", STATE_FAILED_READ_ERROR);

  Assert.deepEqual(
    summarize(Glean.update.statusErrorCodeCompleteStartup),
    { count: 1, sum: READ_ERROR },
    "the updater's error code should be recorded for a complete patch"
  );
  Assert.equal(
    Glean.update.statusErrorCode
      .get("complete_startup", "READ_ERROR")
      .testGetValue(),
    1,
    "the updater's error code should be recorded by name for a complete patch"
  );
});

add_task(async function testStatusErrorCodeWithoutDelimiter() {
  
  
  await runPostUpdateProcessing("partial", STATE_FAILED);

  Assert.deepEqual(
    summarize(Glean.update.statusErrorCodePartialStartup),
    { count: 1, sum: INVALID_UPDATER_STATUS_CODE },
    "a failed status with no error code should record the invalid status code"
  );
  Assert.equal(
    Glean.update.statusErrorCode
      .get("partial_startup", "INVALID_UPDATER_STATUS_CODE")
      .testGetValue(),
    1,
    "a failed status with no error code should record the invalid status code by name"
  );
});

add_task(async function testStatusErrorCodeAtOrAbove100() {
  await runPostUpdateProcessing(
    "partial",
    STATE_FAILED + ": " + BACKGROUND_TASK_SHARING_VIOLATION
  );

  Assert.equal(
    Glean.update.statusErrorCode
      .get("partial_startup", "BACKGROUND_TASK_SHARING_VIOLATION")
      .testGetValue(),
    1,
    "an error code at or above 100 should be recorded by name"
  );
});

add_task(async function testUnknownStatusErrorCode() {
  await runPostUpdateProcessing("partial", STATE_FAILED + ": 254");

  Assert.equal(
    Glean.update.statusErrorCode
      .get("partial_startup", "__other__")
      .testGetValue(),
    1,
    "an error code without a name should be recorded as __other__"
  );
});

add_task(function testStatusErrorCodeNames() {
  const codes = {
    LOADSOURCE_ERROR_WRONG_SIZE,
    CRC_ERROR,
    WRITE_ERROR,
    UPDATER_QUOTED_PATH_MEM_ERROR,
    MAR_CHANNEL_MISMATCH_ERROR,
    UPDATE_SETTINGS_FILE_CHANNEL,
    SERVICE_COULD_NOT_COPY_UPDATER,
    SERVICE_INVALID_WORKING_DIR_PATH_ERROR,
    INVALID_CALLBACK_DIR_ERROR,
    ERR_OLDER_VERSION_OR_SAME_BUILD,
    ERR_CHANNEL_CHANGE,
    INVALID_UPDATER_STATUS_CODE,
    BACKGROUND_TASK_SHARING_VIOLATION,
    ELEVATED_UPDATE_HELPER_INSTALL_ERROR,
  };
  for (const [name, code] of Object.entries(codes)) {
    Services.fog.testResetFOG();
    AUSTLMY.pingStatusErrorCode("UnknownStage", code);
    Assert.equal(
      Glean.update.statusErrorCode.get("unknown_stage", name).testGetValue(),
      1,
      `error code ${code} should be recorded as ${name}`
    );
  }
});

add_task(function testStatusErrorCodeNamesAreLabels() {
  for (const [code, name] of STATUS_ERROR_CODE_NAMES) {
    Services.fog.testResetFOG();
    AUSTLMY.pingStatusErrorCode("UnknownStage", code);
    Assert.equal(
      Glean.update.statusErrorCode
        .get("unknown_stage", "__other__")
        .testGetValue(),
      null,
      `${name} should be a label of update.status_error_code`
    );
  }
});

add_task(async function testNonFailedStatusRecordsNoErrorCode() {
  await runPostUpdateProcessing("partial", STATE_SUCCEEDED);

  Assert.deepEqual(
    summarize(Glean.update.statusErrorCodePartialStartup),
    { count: 0, sum: 0 },
    "a non-failed status should not record an error code"
  );
  Assert.equal(
    Glean.update.statusErrorCode
      .get("partial_startup", "__other__")
      .testGetValue(),
    null,
    "a non-failed status should not record an error code by name"
  );

  await doTestFinish();
});
