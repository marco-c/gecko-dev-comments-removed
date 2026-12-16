


"use strict";




add_task(async function write_from_profile_before_change_blocker() {
  const dir = await IOUtils.createUniqueDirectory(
    PathUtils.profileDir,
    "shutdown-write"
  );
  const database = await SQLiteKeyValueService.getOrCreate(dir, "db");
  await database.put("before", 1);

  
  
  
  
  AsyncShutdown.profileBeforeChange.addBlocker(
    "kvstore test: write during profileBeforeChange",
    async () => {
      try {
        await database.put("during-shutdown", 2);
        Assert.equal(await database.get("during-shutdown"), 2);
      } catch (e) {
        Assert.ok(false, `write during profileBeforeChange rejected: ${e}`);
      }
    }
  );
});
