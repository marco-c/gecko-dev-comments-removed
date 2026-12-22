









"use strict";

add_setup(async function setup() {
  await SpecialPowers.pushPrefEnv({ set: [["ui.prefersReducedMotion", 0]] });
  await useEngineWithoutSuggestions();
});

add_task(async function theCollapseRuns() {
  let tab = await NewtabSearchbarTestUtils.openNewTabPage();

  await NewtabSearchbarTestUtils.promiseAutocompleteResultPopup({
    browser: tab.linkedBrowser,
    value: "https://example.com/",
  });

  
  await NewtabSearchbarTestUtils.spawn(tab.linkedBrowser, [], async () => {
    let utils = NewtabSearchbarContentTestUtils;
    let bar = utils.getUrlbar(content);
    Assert.ok(
      bar.panel.matches(":popover-open"),
      "The view is in the top layer"
    );

    bar.view.close();
    Assert.ok(
      bar.hasAttribute("popover-closing"),
      "The view collapses rather than vanishing"
    );
    Assert.ok(
      bar.panel.matches(":popover-open"),
      "It keeps the top layer to collapse in"
    );

    await utils.promiseViewSettled(content);
    Assert.ok(
      !bar.panel.matches(":popover-open"),
      "The view gives the top layer back once it has collapsed"
    );
  });

  BrowserTestUtils.removeTab(tab);
});
