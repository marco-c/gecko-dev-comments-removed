


"use strict";


const perfMetadata = buildPerfMetadata({
  name: "browser_addClickListenersToHiddenNodes.js",
  description:
    "Audit a11y performance when adding click listeners to 10000 hidden nodes.",
});

addAccessibleTask(``, async function testClickListenersOnHiddenNodes(browser) {
  info("Setting up many hidden nodes");
  let showEvt = waitForEvent(EVENT_SHOW, "container");
  await invokeContentTask(browser, [LARGE_NODE_COUNT], count => {
    content.document.body.innerHTML =
      `<div id="container" role="group">` +
      `<div style="display: none;">` +
      Array.from(new Array(count), () => `<span>hidden</span>`).join(" ") +
      `</div><span id="sentinel">sentinel</span></div>`;
  });
  info("Waiting for show event");
  await showEvt;

  await timeThis(async () => {
    info("Adding click listeners to hidden nodes, then to a rendered one");
    
    
    const sentinelShown = waitForEvent(EVENT_SHOW, "sentinel");
    await invokeContentTask(browser, [], () => {
      for (const span of content.document.querySelectorAll(
        "#container > div > span"
      )) {
        span.addEventListener("click", () => {});
      }
      content.document
        .getElementById("sentinel")
        .addEventListener("click", () => {});
    });
    await sentinelShown;
    info("Done adding click listeners");
  });
});
