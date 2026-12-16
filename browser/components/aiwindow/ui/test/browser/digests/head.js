


"use strict";


Services.scriptloader.loadSubScript(
  new URL("head-common.js", getRootDirectory(gTestPath)).href,
  this
);

add_setup(async function () {
  await SpecialPowers.pushPrefEnv({
    set: [["browser.smartwindow.memories.dailyDigest.enabled", true]],
  });
});




async function deleteAllDigests() {
  const { DigestStore } = ChromeUtils.importESModule(
    "moz-src:///browser/components/aiwindow/models/memories/digests/DigestStore.sys.mjs"
  );
  for (const { id } of await DigestStore.getDigests()) {
    await DigestStore.deleteDigest(id);
  }
}
