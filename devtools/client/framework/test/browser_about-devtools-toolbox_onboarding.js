


"use strict";




add_task(async function () {
  
  await pushPref("devtools.aboutdebugging.local-tab-debugging", false);

  registerCleanupFunction(() => {
    Services.prefs.clearUserPref("devtools.allow-about-toolbox-url");
  });

  const targetTab = await addTab("data:text/html,test page");
  const { browserId } = targetTab.linkedBrowser;

  let { document, tab } = await openAboutToolbox({
    type: "tab",
    id: browserId,
  });

  info("Wait for the onboarding page accept button");
  let button = await waitFor(() =>
    document.querySelector(".qa-onboarding-page button")
  );

  info("Click the button to allow opening the toolbox");
  let onToolboxReady = gDevTools.once("toolbox-ready");
  button.click();
  await onToolboxReady;

  info("Remove the toolbox tab");
  let onToolboxDestroy = gDevTools.once("toolbox-destroyed");
  await removeTab(tab);
  await onToolboxDestroy;

  info("Reopen the URL a second time");
  ({ document, tab } = await openAboutToolbox({ type: "tab", id: browserId }));

  info("Wait for the onboarding page accept button and the checkbox");
  button = await waitFor(() =>
    document.querySelector(".qa-onboarding-page button")
  );
  const checkbox = await waitFor(() =>
    document.querySelector(`.qa-onboarding-page input[type="checkbox"]`)
  );

  info("Toggle the checkbox to always allow running the toolbox");
  checkbox.click();

  info("Click the button to allow opening the toolbox");
  onToolboxReady = gDevTools.once("toolbox-ready");
  button.click();
  await onToolboxReady;

  info(
    "Reload the toolbox document, it should destroy and re-create a new toolbox"
  );
  onToolboxDestroy = gDevTools.once("toolbox-destroyed");
  onToolboxReady = gDevTools.once("toolbox-ready");
  document.location.reload();
  await onToolboxDestroy;
  await onToolboxReady;

  info("Remove the toolbox tab");
  onToolboxDestroy = gDevTools.once("toolbox-destroyed");
  await removeTab(tab);
  await onToolboxDestroy;

  await removeTab(targetTab);
});
