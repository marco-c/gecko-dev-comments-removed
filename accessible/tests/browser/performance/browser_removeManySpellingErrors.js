


"use strict";


const perfMetadata = buildPerfMetadata({
  name: "browser_removeManySpellingErrors.js",
  description:
    "Audit a11y performance when removing 500 spelling errors from content editable.",
});

addAccessibleTask(
  `<div id="editable" contenteditable></div>`,
  async function testRemoveManySpellingErrors(browser) {
    let changed = waitForEvent(EVENT_TEXT_ATTRIBUTE_CHANGED);
    await invokeContentTask(browser, [SMALL_NODE_COUNT], count => {
      const editable = content.document.getElementById("editable");
      for (let i = 0; i < count; ++i) {
        const p = content.document.createElement("p");
        p.textContent = "tset tset tset";
        editable.append(p);
      }
      editable.focus();
    });
    
    info("Waiting for spell check");
    await changed;
    await timeThis(async () => {
      info("Removing all content from editable");
      let reorder = waitForEvent(EVENT_REORDER, "editable");
      await invokeContentTask(browser, [], () => {
        content.document.getElementById("editable").innerHTML = "";
      });
      info("Waiting for reorder event");
      await reorder;
    });
  }
);
