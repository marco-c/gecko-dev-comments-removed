


"use strict";





function call(object, method, ...args) {
  return new Promise((resolve, reject) => {
    object[method]({ resolve, reject }, ...args);
  });
}

add_task(async function shutdownClosesAllServiceInstances() {
  Services.prefs.setBoolPref("toolkit.asyncshutdown.testing", true);
  const databases = [];
  for (let index = 0; index < 2; index++) {
    const dir = PathUtils.join(PathUtils.profileDir, `instance-${index}`);
    await IOUtils.makeDirectory(dir);
    const service = Cc[
      "@mozilla.org/sqlite-key-value-service;1"
    ].createInstance(Ci.nsIKeyValueService);
    const db = await call(service, "getOrCreate", dir, "db");
    await call(db, "put", "key", index);
    databases.push({ db, dir });
  }
  AsyncShutdown.profileBeforeChange._trigger();
  AsyncShutdown.sendTelemetry._trigger();
  for (const { db, dir } of databases) {
    await Assert.rejects(call(db, "get", "key", null), /abort/i);
    
    
    
    const file = new FileUtils.File(PathUtils.join(dir, "kvstore.sqlite"));
    file.moveTo(null, "kvstore.sqlite.closed");
  }
});
