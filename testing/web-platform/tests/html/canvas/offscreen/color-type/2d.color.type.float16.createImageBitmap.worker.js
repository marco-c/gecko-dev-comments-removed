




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
  const source = newFloat16Context(1, 1);
  source.fillStyle = color(0.3, 0.5, 0.7);
  source.fillRect(0, 0, 1, 1);
  ctx.drawImage(await createImageBitmap(source.canvas), 0, 0);
  assertPixel(ctx, 0, 0, [0.3, 0.5, 0.7, 1], 'ImageBitmap of a float16 canvas');

  const imageData = new ImageData(new Float16Array([0.9, 0.1, 0.5, 1]), 1, 1,
                                  {colorSpace, pixelFormat: 'rgba-float16'});
  ctx.drawImage(await createImageBitmap(imageData), 1, 0);
  assertPixel(ctx, 1, 0, [0.9, 0.1, 0.5, 1], 'ImageBitmap of float16 ImageData');
}, "Drawing an ImageBitmap of float16 data keeps its precision in a srgb canvas");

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
  const source = newFloat16Context(1, 1);
  source.fillStyle = color(0.3, 0.5, 0.7);
  source.fillRect(0, 0, 1, 1);
  ctx.drawImage(await createImageBitmap(source.canvas), 0, 0);
  assertPixel(ctx, 0, 0, [0.3, 0.5, 0.7, 1], 'ImageBitmap of a float16 canvas');

  const imageData = new ImageData(new Float16Array([0.9, 0.1, 0.5, 1]), 1, 1,
                                  {colorSpace, pixelFormat: 'rgba-float16'});
  ctx.drawImage(await createImageBitmap(imageData), 1, 0);
  assertPixel(ctx, 1, 0, [0.9, 0.1, 0.5, 1], 'ImageBitmap of float16 ImageData');
}, "Drawing an ImageBitmap of float16 data keeps its precision in a srgb-linear canvas");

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
  const source = newFloat16Context(1, 1);
  source.fillStyle = color(0.3, 0.5, 0.7);
  source.fillRect(0, 0, 1, 1);
  ctx.drawImage(await createImageBitmap(source.canvas), 0, 0);
  assertPixel(ctx, 0, 0, [0.3, 0.5, 0.7, 1], 'ImageBitmap of a float16 canvas');

  const imageData = new ImageData(new Float16Array([0.9, 0.1, 0.5, 1]), 1, 1,
                                  {colorSpace, pixelFormat: 'rgba-float16'});
  ctx.drawImage(await createImageBitmap(imageData), 1, 0);
  assertPixel(ctx, 1, 0, [0.9, 0.1, 0.5, 1], 'ImageBitmap of float16 ImageData');
}, "Drawing an ImageBitmap of float16 data keeps its precision in a display-p3 canvas");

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
  const source = newFloat16Context(1, 1);
  source.fillStyle = color(0.3, 0.5, 0.7);
  source.fillRect(0, 0, 1, 1);
  ctx.drawImage(await createImageBitmap(source.canvas), 0, 0);
  assertPixel(ctx, 0, 0, [0.3, 0.5, 0.7, 1], 'ImageBitmap of a float16 canvas');

  const imageData = new ImageData(new Float16Array([0.9, 0.1, 0.5, 1]), 1, 1,
                                  {colorSpace, pixelFormat: 'rgba-float16'});
  ctx.drawImage(await createImageBitmap(imageData), 1, 0);
  assertPixel(ctx, 1, 0, [0.9, 0.1, 0.5, 1], 'ImageBitmap of float16 ImageData');
}, "Drawing an ImageBitmap of float16 data keeps its precision in a display-p3-linear canvas");

done();
