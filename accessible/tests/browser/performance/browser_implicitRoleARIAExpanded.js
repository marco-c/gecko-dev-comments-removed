


"use strict";


const perfMetadata = buildPerfMetadata({
  name: "browser_implicitRoleARIAExpanded.js",
  description:
    "Audit a11y performance when adding 10000 elements with implicit ARIA roles",
});





addAccessibleTask(
  `<div id="container" role="group" style="display:none"></div>`,
  async function testImplicitRoleARIAExpanded(browser) {
    await timeThis(async () => {
      info("Adding many implicit-role elements with aria-expanded");
      await invokeContentTask(browser, [LARGE_NODE_COUNT], count => {
        const container = content.document.getElementById("container");
        for (let c = 0; c < count; ++c) {
          const button = content.document.createElement("button");
          button.setAttribute("aria-expanded", "false");
          container.append(button);
        }
      });
      info("Showing container");
      
      
      
      
      let containerShown = waitForEvent(EVENT_SHOW, "container");
      await invokeContentTask(browser, [], () => {
        content.document
          .getElementById("container")
          .style.removeProperty("display");
      });
      await containerShown;
    });
  }
);
