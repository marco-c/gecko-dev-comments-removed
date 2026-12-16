


"use strict";





add_task(async function firstUseAfterShutdownRejects() {
  Services.prefs.setBoolPref("toolkit.asyncshutdown.testing", true);
  const dir = PathUtils.join(PathUtils.profileDir, "late-registration");
  await IOUtils.makeDirectory(dir);
  AsyncShutdown.profileBeforeChange._trigger();
  AsyncShutdown.sendTelemetry._trigger();
  await Assert.rejects(SQLiteKeyValueService.getOrCreate(dir, "db"), /abort/i);
  
  Assert.ok(
    !new FileUtils.File(PathUtils.join(dir, "kvstore.sqlite")).exists()
  );
});
