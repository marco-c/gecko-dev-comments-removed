


"use strict";







add_setup(async function setup() {
  await SpecialPowers.pushPrefEnv({ set: [["ui.prefersReducedMotion", 0]] });
  SearchbarTestUtils.registerZeroPrefixProvider("searchbar");
});

add_task(async function theCollapseRuns() {
  let searchbar = document.getElementById("searchbar-new");

  await SearchbarTestUtils.promiseAutocompleteResultPopup({
    value: "",
    window,
  });
  Assert.ok(
    searchbar.panel.matches(":popover-open"),
    "The view is in the top layer"
  );

  
  searchbar.view.close();
  Assert.ok(
    searchbar.hasAttribute("popover-closing"),
    "The view collapses rather than vanishing"
  );
  Assert.ok(
    searchbar.panel.matches(":popover-open"),
    "It keeps the top layer to collapse in"
  );

  await SearchbarTestUtils.promiseViewSettled(window);
  Assert.ok(
    !searchbar.panel.matches(":popover-open"),
    "The view gives the top layer back once it has collapsed"
  );
});
