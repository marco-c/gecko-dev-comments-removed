




importScripts("/resources/testharness.js");
importScripts("/html/canvas/resources/canvas-tests.js");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d', {colorSpace: "srgb", colorType: "float16"});

  const colorSpace = 'srgb';
  
  function color(r, g, b, a = 1) {
    return `color(${colorSpace} ${r} ${g} ${b} / ${a})`;
  }
  
  function tolerance(value) {
    return Math.max(1, Math.abs(value)) / 640;
  }
  function assertPixel(context, x, y, expected, label) {
    const data = context.getImageData(x, y, 1, 1, {pixelFormat: 'rgba-float16'}).data;
    for (let c = 0; c < 4; ++c) {
      assert_approx_equals(data[c], expected[c], tolerance(expected[c]),
                           `${label}: pixel (${x}, ${y}) channel ${c}`);
    }
  }
  
  function newFloat16Context(width, height) {
    return new OffscreenCanvas(width, height).getContext(
        '2d', {colorSpace, colorType: 'float16'});
  }
  
  
  const imageDatas = {
    'createImageData(sw, sh)': ctx.createImageData(1, 1),
    'createImageData(sw, sh, {})': ctx.createImageData(1, 1, {}),
    'getImageData(sx, sy, sw, sh)': ctx.getImageData(0, 0, 1, 1),
    'getImageData(sx, sy, sw, sh, {})': ctx.getImageData(0, 0, 1, 1, {}),
  };
  for (const [label, imageData] of Object.entries(imageDatas)) {
    assert_equals(imageData.pixelFormat, 'rgba-unorm8', `${label}: pixelFormat`);
    assert_true(imageData.data instanceof Uint8ClampedArray, `${label}: data is a Uint8ClampedArray`);
    assert_equals(imageData.colorSpace, colorSpace, `${label}: colorSpace`);
  }
}, "createImageData() and getImageData() default to rgba-unorm8 in a srgb float16 canvas");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d', {colorSpace: "srgb-linear", colorType: "float16"});

  const colorSpace = 'srgb-linear';
  
  function color(r, g, b, a = 1) {
    return `color(${colorSpace} ${r} ${g} ${b} / ${a})`;
  }
  
  function tolerance(value) {
    return Math.max(1, Math.abs(value)) / 640;
  }
  function assertPixel(context, x, y, expected, label) {
    const data = context.getImageData(x, y, 1, 1, {pixelFormat: 'rgba-float16'}).data;
    for (let c = 0; c < 4; ++c) {
      assert_approx_equals(data[c], expected[c], tolerance(expected[c]),
                           `${label}: pixel (${x}, ${y}) channel ${c}`);
    }
  }
  
  function newFloat16Context(width, height) {
    return new OffscreenCanvas(width, height).getContext(
        '2d', {colorSpace, colorType: 'float16'});
  }
  
  
  const imageDatas = {
    'createImageData(sw, sh)': ctx.createImageData(1, 1),
    'createImageData(sw, sh, {})': ctx.createImageData(1, 1, {}),
    'getImageData(sx, sy, sw, sh)': ctx.getImageData(0, 0, 1, 1),
    'getImageData(sx, sy, sw, sh, {})': ctx.getImageData(0, 0, 1, 1, {}),
  };
  for (const [label, imageData] of Object.entries(imageDatas)) {
    assert_equals(imageData.pixelFormat, 'rgba-unorm8', `${label}: pixelFormat`);
    assert_true(imageData.data instanceof Uint8ClampedArray, `${label}: data is a Uint8ClampedArray`);
    assert_equals(imageData.colorSpace, colorSpace, `${label}: colorSpace`);
  }
}, "createImageData() and getImageData() default to rgba-unorm8 in a srgb-linear float16 canvas");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d', {colorSpace: "display-p3", colorType: "float16"});

  const colorSpace = 'display-p3';
  
  function color(r, g, b, a = 1) {
    return `color(${colorSpace} ${r} ${g} ${b} / ${a})`;
  }
  
  function tolerance(value) {
    return Math.max(1, Math.abs(value)) / 640;
  }
  function assertPixel(context, x, y, expected, label) {
    const data = context.getImageData(x, y, 1, 1, {pixelFormat: 'rgba-float16'}).data;
    for (let c = 0; c < 4; ++c) {
      assert_approx_equals(data[c], expected[c], tolerance(expected[c]),
                           `${label}: pixel (${x}, ${y}) channel ${c}`);
    }
  }
  
  function newFloat16Context(width, height) {
    return new OffscreenCanvas(width, height).getContext(
        '2d', {colorSpace, colorType: 'float16'});
  }
  
  
  const imageDatas = {
    'createImageData(sw, sh)': ctx.createImageData(1, 1),
    'createImageData(sw, sh, {})': ctx.createImageData(1, 1, {}),
    'getImageData(sx, sy, sw, sh)': ctx.getImageData(0, 0, 1, 1),
    'getImageData(sx, sy, sw, sh, {})': ctx.getImageData(0, 0, 1, 1, {}),
  };
  for (const [label, imageData] of Object.entries(imageDatas)) {
    assert_equals(imageData.pixelFormat, 'rgba-unorm8', `${label}: pixelFormat`);
    assert_true(imageData.data instanceof Uint8ClampedArray, `${label}: data is a Uint8ClampedArray`);
    assert_equals(imageData.colorSpace, colorSpace, `${label}: colorSpace`);
  }
}, "createImageData() and getImageData() default to rgba-unorm8 in a display-p3 float16 canvas");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d', {colorSpace: "display-p3-linear", colorType: "float16"});

  const colorSpace = 'display-p3-linear';
  
  function color(r, g, b, a = 1) {
    return `color(${colorSpace} ${r} ${g} ${b} / ${a})`;
  }
  
  function tolerance(value) {
    return Math.max(1, Math.abs(value)) / 640;
  }
  function assertPixel(context, x, y, expected, label) {
    const data = context.getImageData(x, y, 1, 1, {pixelFormat: 'rgba-float16'}).data;
    for (let c = 0; c < 4; ++c) {
      assert_approx_equals(data[c], expected[c], tolerance(expected[c]),
                           `${label}: pixel (${x}, ${y}) channel ${c}`);
    }
  }
  
  function newFloat16Context(width, height) {
    return new OffscreenCanvas(width, height).getContext(
        '2d', {colorSpace, colorType: 'float16'});
  }
  
  
  const imageDatas = {
    'createImageData(sw, sh)': ctx.createImageData(1, 1),
    'createImageData(sw, sh, {})': ctx.createImageData(1, 1, {}),
    'getImageData(sx, sy, sw, sh)': ctx.getImageData(0, 0, 1, 1),
    'getImageData(sx, sy, sw, sh, {})': ctx.getImageData(0, 0, 1, 1, {}),
  };
  for (const [label, imageData] of Object.entries(imageDatas)) {
    assert_equals(imageData.pixelFormat, 'rgba-unorm8', `${label}: pixelFormat`);
    assert_true(imageData.data instanceof Uint8ClampedArray, `${label}: data is a Uint8ClampedArray`);
    assert_equals(imageData.colorSpace, colorSpace, `${label}: colorSpace`);
  }
}, "createImageData() and getImageData() default to rgba-unorm8 in a display-p3-linear float16 canvas");

done();
