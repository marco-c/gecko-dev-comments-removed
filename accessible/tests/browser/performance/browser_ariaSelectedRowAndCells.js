


"use strict";

const A11Y_FEATURES = [
  "DoInitialUpdate",
  "ProcessQueuedCacheUpdate",
  "ContentRemovedNode",
  "ContentRemovedAcc",
  "PruneOrInsertSubtree",
  "ShutdownChildrenInSubtree",
  "ShowEvent",
  "RecvCache",
  "ProcessShowEvent",
  "CoalesceEvents",
  "CoalesceMutationEvents",
  "ProcessHideEvent",
  "SendCache",
  "WillRefresh",
  "AccessibilityServiceInit",
  "PlatformShowHideEvent",
];


const perfMetadata = {
  owner: "Accessibility Team",
  name: "browser_ariaSelectedRowAndCells.js",
  description:
    "Audit a11y performance when moving selection between grid rows with aria-selected on both rows and cells.",
  options: {
    default: {
      extra_args: ["headless"],
      manifest: "perftest.toml",
      manifest_flavor: "browser-chrome",
      perfherder: true,
      perfherder_metrics: [
        { name: "A11Y_TotalTime", unit: "ms", shouldAlert: true },
        ...["parent", "content"].flatMap(process => [
          ...A11Y_FEATURES.map(feature => ({
            name: `A11Y_${feature}_${process}`,
            unit: "ms",
            shouldAlert: false,
          })),
          ...A11Y_FEATURES.map(feature => ({
            name: `A11Y_${feature}_Count_${process}`,
            unit: "iterations",
            shouldAlert: false,
          })),
        ]),
      ],
      try_platform: ["linux", "mac", "win"],
      verbose: true,
    },
  },
};

const ROW_COUNT = 150;
const COL_COUNT = 20;
const STEPS = 20;

function buildGrid() {
  let rows = "";
  for (let r = 0; r < ROW_COUNT; ++r) {
    let cells = "";
    for (let c = 0; c < COL_COUNT; ++c) {
      cells += `<td role="gridcell" tabindex="-1">R${r} C${c}</td>`;
    }
    rows += `<tr role="row">${cells}</tr>`;
  }
  return `<table id="grid" role="grid" aria-multiselectable="true"><tbody id="tbody">${rows}</tbody></table>`;
}



addAccessibleTask(
  buildGrid(),
  async function testAriaSelectedRowAndCells(browser) {
    await timeThis(async () => {
      for (let step = 0; step < STEPS; ++step) {
        info(`Selecting row ${step}`);
        const selWithin = waitForEvent(EVENT_SELECTION_WITHIN, "grid");
        await invokeContentTask(browser, [step], row => {
          const rows = content.document.getElementById("tbody").rows;
          if (row > 0) {
            const prev = rows[row - 1];
            prev.removeAttribute("aria-selected");
            for (const td of prev.cells) {
              td.removeAttribute("aria-selected");
            }
          }
          const tr = rows[row];
          tr.setAttribute("aria-selected", "true");
          for (const td of tr.cells) {
            td.setAttribute("aria-selected", "true");
          }
        });
        await selWithin;
      }
    });
  }
);
