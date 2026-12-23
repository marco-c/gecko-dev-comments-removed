


"use strict";








add_setup(async function setup() {
  await SpecialPowers.pushPrefEnv({ set: [["ui.prefersReducedMotion", 0]] });
  UrlbarTestUtils.registerZeroPrefixProvider();
  await PlacesUtils.history.clear();
  await PlacesUtils.bookmarks.eraseEverything();
});

add_task(async function reduceMotionDuringCollapse() {
  await UrlbarTestUtils.promiseAutocompleteResultPopup({ value: "", window });
  Assert.ok(gURLBar.panel.matches(":popover-open"), "View is in the top layer");

  
  gURLBar.view.close();
  Assert.ok(gURLBar.hasAttribute("popover-closing"), "Collapse is in flight");

  await SpecialPowers.pushPrefEnv({ set: [["ui.prefersReducedMotion", 1]] });

  await TestUtils.waitForCondition(
    () => !gURLBar.hasAttribute("popover-closing"),
    "Collapse finishes and gives up popover-closing"
  );
  Assert.ok(!gURLBar.panel.matches(":popover-open"), "View left the top layer");
  Assert.ok(!gURLBar.hasAttribute("popover-open"), "popover-open is cleared");

  await SpecialPowers.popPrefEnv();
});
