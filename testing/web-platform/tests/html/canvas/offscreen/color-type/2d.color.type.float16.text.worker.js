




importScripts("/resources/testharness.js");
importScripts("/html/canvas/resources/canvas-tests.js");

promise_test(async t => {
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
  const font = new FontFace('CanvasTest', "url('/fonts/CanvasTest.ttf')");
  font.load();
  self.fonts.add(font);
  await self.fonts.ready;
  
  
  ctx.font = '67px CanvasTest';
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillText('AA', 0, 50);
  assertPixel(ctx, 25, 25, [0.3, 0.5, 0.7, 1], 'fillText');
  assertPixel(ctx, 75, 25, [0.3, 0.5, 0.7, 1], 'fillText');

  
  ctx.clearRect(0, 0, 100, 50);
  ctx.font = '20px CanvasTest';
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 40;
  ctx.strokeText('A', 40, 35);
  assertPixel(ctx, 48, 28, [0.9, 0.1, 0.5, 1], 'strokeText');
}, "fillText() and strokeText() keep float16 precision in a srgb canvas");

promise_test(async t => {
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
  const font = new FontFace('CanvasTest', "url('/fonts/CanvasTest.ttf')");
  font.load();
  self.fonts.add(font);
  await self.fonts.ready;
  
  
  ctx.font = '67px CanvasTest';
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillText('AA', 0, 50);
  assertPixel(ctx, 25, 25, [0.3, 0.5, 0.7, 1], 'fillText');
  assertPixel(ctx, 75, 25, [0.3, 0.5, 0.7, 1], 'fillText');

  
  ctx.clearRect(0, 0, 100, 50);
  ctx.font = '20px CanvasTest';
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 40;
  ctx.strokeText('A', 40, 35);
  assertPixel(ctx, 48, 28, [0.9, 0.1, 0.5, 1], 'strokeText');
}, "fillText() and strokeText() keep float16 precision in a srgb-linear canvas");

promise_test(async t => {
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
  const font = new FontFace('CanvasTest', "url('/fonts/CanvasTest.ttf')");
  font.load();
  self.fonts.add(font);
  await self.fonts.ready;
  
  
  ctx.font = '67px CanvasTest';
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillText('AA', 0, 50);
  assertPixel(ctx, 25, 25, [0.3, 0.5, 0.7, 1], 'fillText');
  assertPixel(ctx, 75, 25, [0.3, 0.5, 0.7, 1], 'fillText');

  
  ctx.clearRect(0, 0, 100, 50);
  ctx.font = '20px CanvasTest';
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 40;
  ctx.strokeText('A', 40, 35);
  assertPixel(ctx, 48, 28, [0.9, 0.1, 0.5, 1], 'strokeText');
}, "fillText() and strokeText() keep float16 precision in a display-p3 canvas");

promise_test(async t => {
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
  const font = new FontFace('CanvasTest', "url('/fonts/CanvasTest.ttf')");
  font.load();
  self.fonts.add(font);
  await self.fonts.ready;
  
  
  ctx.font = '67px CanvasTest';
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillText('AA', 0, 50);
  assertPixel(ctx, 25, 25, [0.3, 0.5, 0.7, 1], 'fillText');
  assertPixel(ctx, 75, 25, [0.3, 0.5, 0.7, 1], 'fillText');

  
  ctx.clearRect(0, 0, 100, 50);
  ctx.font = '20px CanvasTest';
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 40;
  ctx.strokeText('A', 40, 35);
  assertPixel(ctx, 48, 28, [0.9, 0.1, 0.5, 1], 'strokeText');
}, "fillText() and strokeText() keep float16 precision in a display-p3-linear canvas");

done();
