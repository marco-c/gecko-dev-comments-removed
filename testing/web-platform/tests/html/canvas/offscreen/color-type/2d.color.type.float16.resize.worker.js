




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
  canvas.width = 50;
  canvas.height = 20;
  _assertSame(ctx.getContextAttributes().colorType, 'float16', "ctx.getContextAttributes().colorType", "'float16'");
  _assertSame(ctx.getContextAttributes().colorSpace, colorSpace, "ctx.getContextAttributes().colorSpace", "colorSpace");
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillRect(0, 0, 50, 20);
  assertPixel(ctx, 25, 10, [0.3, 0.5, 0.7, 1], 'after resizing');
}, "Resizing a srgb float16 canvas keeps its color type");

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
  canvas.width = 50;
  canvas.height = 20;
  _assertSame(ctx.getContextAttributes().colorType, 'float16', "ctx.getContextAttributes().colorType", "'float16'");
  _assertSame(ctx.getContextAttributes().colorSpace, colorSpace, "ctx.getContextAttributes().colorSpace", "colorSpace");
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillRect(0, 0, 50, 20);
  assertPixel(ctx, 25, 10, [0.3, 0.5, 0.7, 1], 'after resizing');
}, "Resizing a srgb-linear float16 canvas keeps its color type");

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
  canvas.width = 50;
  canvas.height = 20;
  _assertSame(ctx.getContextAttributes().colorType, 'float16', "ctx.getContextAttributes().colorType", "'float16'");
  _assertSame(ctx.getContextAttributes().colorSpace, colorSpace, "ctx.getContextAttributes().colorSpace", "colorSpace");
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillRect(0, 0, 50, 20);
  assertPixel(ctx, 25, 10, [0.3, 0.5, 0.7, 1], 'after resizing');
}, "Resizing a display-p3 float16 canvas keeps its color type");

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
  canvas.width = 50;
  canvas.height = 20;
  _assertSame(ctx.getContextAttributes().colorType, 'float16', "ctx.getContextAttributes().colorType", "'float16'");
  _assertSame(ctx.getContextAttributes().colorSpace, colorSpace, "ctx.getContextAttributes().colorSpace", "colorSpace");
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fillRect(0, 0, 50, 20);
  assertPixel(ctx, 25, 10, [0.3, 0.5, 0.7, 1], 'after resizing');
}, "Resizing a display-p3-linear float16 canvas keeps its color type");

done();
