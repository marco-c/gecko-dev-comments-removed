



"use strict";




addAccessibleTask(
  `
<svg width="400" height="300">
  <g transform="translate(100, 50)">
    <rect id="inG" aria-label="inG" width="20" height="10"/>
  </g>
  <rect id="selfTransformed" aria-label="selfTransformed" width="20" height="10"
        transform="translate(100, 100)"/>
  <g id="accG" transform="translate(100, 150)">
    <title>accG</title>
    <rect id="inAccG" aria-label="inAccG" x="5" y="5" width="20" height="10"/>
  </g>
  <g id="scaledAccG" transform="translate(300, 150) scale(2)">
    <title>scaledAccG</title>
    <rect id="inScaledAccG" aria-label="inScaledAccG" x="5" y="5" width="20"
          height="10"/>
  </g>
  <g id="nested" transform="translate(200, 0)">
    <g transform="translate(0, 50)">
      <g transform="scale(2)">
        <rect id="inNested" aria-label="inNested" width="20" height="10"/>
      </g>
    </g>
  </g>
</svg>
  `,
  async function testTransform(browser, docAcc) {
    for (const id of [
      "inG",
      "selfTransformed",
      "accG",
      "inAccG",
      "scaledAccG",
      "inScaledAccG",
      "inNested",
    ]) {
      await testBoundsWithContent(docAcc, id, browser);
    }

    info("Changing transform on outer nested group");
    await invokeContentTask(browser, [], () => {
      content.document
        .getElementById("nested")
        .setAttribute("transform", "translate(250, 20)");
    });
    await waitForContentPaint(browser);
    await testBoundsWithContent(docAcc, "inNested", browser);

    info("Moving child of scaled group");
    await invokeContentTask(browser, [], () => {
      content.document.getElementById("inScaledAccG").setAttribute("x", "15");
    });
    await waitForContentPaint(browser);
    for (const id of ["scaledAccG", "inScaledAccG"]) {
      await testBoundsWithContent(docAcc, id, browser);
    }
  },
  { topLevel: true, iframe: true, remoteIframe: true }
);





addAccessibleTask(
  `
<svg width="400" height="300">
  <g transform="translate(100, 50)">
    <g transform="translate(10, 5)">
      <foreignObject width="60" height="20">
        <div xmlns="http://www.w3.org/1999/xhtml"><p id="fo">fo</p></div>
      </foreignObject>
    </g>
  </g>
  <g transform="translate(100, 150)">
    <text id="text" x="10" y="15">text</text>
  </g>
</svg>
  `,
  async function testForeignObjectAndText(browser, docAcc) {
    for (const id of ["fo", "text"]) {
      await testBoundsWithContent(docAcc, id, browser);
    }
  },
  { topLevel: true, iframe: true, remoteIframe: true }
);
