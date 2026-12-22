


"use strict";

function waitForDbUpdatePropagation() {
  let { promise, resolve } = Promise.withResolvers();

  Services.obs.addObserver(function observer(subject, topic) {
    if (topic == "sps-profiles-updated") {
      Services.obs.removeObserver(observer, "sps-profiles-updated");
      resolve();
    }
  }, "sps-profiles-updated");

  return promise;
}

function triggerDbUpdate() {
  let dbUpdate = waitForDbUpdatePropagation();
  Services.obs.notifyObservers(null, "pds-datastore-changed");
  return dbUpdate;
}

add_task(async function test_windowTitle() {
  
  
  
  let dbUpdate = waitForDbUpdatePropagation();
  await initGroupDatabase();
  await dbUpdate;

  
  
  
  
  await SelectableProfileService.uninit();
  await SelectableProfileService.init();

  const profileName = SelectableProfileService.currentProfile.name;

  
  Assert.ok(
    !document.title.includes(profileName),
    "The profile name is not in the window title"
  );

  
  
  let newProfile = await SelectableProfileService.createNewProfile(
    false,
    null,
    "tests"
  );
  await TestUtils.waitForCondition(
    () => document.title.includes(profileName),
    "The profile name is in the window title"
  );

  await SelectableProfileService.deleteProfile(newProfile);
  await TestUtils.waitForCondition(
    () => !document.title.includes(profileName),
    "The profile name is not in the window title"
  );

  
  let connection = await openDatabase();
  await connection.execute(
    "INSERT INTO Profiles (id,path,name,avatar,themeId,themeFg,themeBg) VALUES (?, ?, ?, ?, ?, ?, ?)",
    [55, "somewhere", "new profile", "briefcase", "other", "red", "blue"]
  );
  await connection.close();

  await triggerDbUpdate();
  await TestUtils.waitForCondition(
    () => document.title.includes(profileName),
    "The profile name is in the window title"
  );

  await SelectableProfileService.uninit();

  Assert.ok(
    !document.title.includes(profileName),
    "The profile name is not in the window title"
  );
});
