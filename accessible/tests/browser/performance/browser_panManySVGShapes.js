


"use strict";


const perfMetadata = buildPerfMetadata({
  name: "browser_panManySVGShapes.js",
  description:
    "Audit a11y performance when panning an SVG workspace containing 2000 transformed groups nested in chains, each with an ARIA labelled path and a text label. Modelled on the Blockly workspace in bug 2059322.",
});

const NAMESPACE_URI = "http://www.w3.org/2000/svg";
const NUM_PAN_STEPS = 20;


const SHAPES_PER_ROW = 40;
const COLUMN_WIDTH = 15;
const ROW_HEIGHT = 8;

const SHAPE_PATH = "M0 0h10v5h-10z";

addAccessibleTask(
  `<svg id="workspace" width="600" height="400" viewBox="0 0 600 400"
        style="display:none;">
     <g id="canvas"></g>
   </svg>`,
  async function testPanManySVGShapes(browser) {
    info(`Adding ${MEDIUM_NODE_COUNT} shapes to the workspace`);
    const workspaceShown = waitForEvent(EVENT_SHOW, "workspace");
    
    
    
    await invokeContentTask(
      browser,
      [
        NAMESPACE_URI,
        MEDIUM_NODE_COUNT,
        SHAPES_PER_ROW,
        COLUMN_WIDTH,
        ROW_HEIGHT,
        SHAPE_PATH,
      ],
      (namespaceURI, numShapes, shapesPerRow, columnWidth, rowHeight, path) => {
        const doc = content.document;
        const canvas = doc.getElementById("canvas");
        
        
        
        
        
        const cols = [];
        for (let i = 0; i < numShapes; i++) {
          const group = doc.createElementNS(namespaceURI, "g");
          const col = i % shapesPerRow;
          if (!cols[col]) {
            
            group.setAttribute(
              "transform",
              `translate(${col * columnWidth}, 0)`
            );
            canvas.append(group);
          } else {
            
            group.setAttribute("transform", `translate(0, ${rowHeight})`);
            cols[col].append(group);
          }
          cols[col] = group;
          const shape = doc.createElementNS(namespaceURI, "path");
          shape.setAttribute("d", path);
          
          shape.setAttribute("aria-label", `block ${i}`);
          group.append(shape);
          const label = doc.createElementNS(namespaceURI, "text");
          label.setAttribute("y", "4");
          label.setAttribute("font-size", "4");
          label.textContent = i;
          group.append(label);
        }
        content.document
          .getElementById("workspace")
          .style.removeProperty("display");
      }
    );
    info("Waiting for the workspace's show event");
    await workspaceShown;

    await timeThis(async () => {
      info(`Panning the workspace ${NUM_PAN_STEPS} times`);
      for (let step = 0; step < NUM_PAN_STEPS; step++) {
        await invokeContentTask(browser, [step], panStep => {
          const canvas = content.document.getElementById("canvas");
          
          canvas.setAttribute("transform", `translate(${panStep}, ${panStep})`);
        });
        
        
        await waitForContentPaint(browser);
      }
    });
  }
);
