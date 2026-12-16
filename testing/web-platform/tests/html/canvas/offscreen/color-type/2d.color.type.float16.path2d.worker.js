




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
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fill(new Path2D('M 10 5 h 80 v 40 h -80 Z'));
  assertPixel(ctx, 50, 25, [0.3, 0.5, 0.7, 1], 'fill');

  ctx.clearRect(0, 0, 100, 50);
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 20;
  ctx.stroke(new Path2D('M 0 25 H 100'));
  assertPixel(ctx, 50, 25, [0.9, 0.1, 0.5, 1], 'stroke');
}, "Filling and stroking a Path2D keeps float16 precision in a srgb canvas");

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
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fill(new Path2D('M 10 5 h 80 v 40 h -80 Z'));
  assertPixel(ctx, 50, 25, [0.3, 0.5, 0.7, 1], 'fill');

  ctx.clearRect(0, 0, 100, 50);
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 20;
  ctx.stroke(new Path2D('M 0 25 H 100'));
  assertPixel(ctx, 50, 25, [0.9, 0.1, 0.5, 1], 'stroke');
}, "Filling and stroking a Path2D keeps float16 precision in a srgb-linear canvas");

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
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fill(new Path2D('M 10 5 h 80 v 40 h -80 Z'));
  assertPixel(ctx, 50, 25, [0.3, 0.5, 0.7, 1], 'fill');

  ctx.clearRect(0, 0, 100, 50);
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 20;
  ctx.stroke(new Path2D('M 0 25 H 100'));
  assertPixel(ctx, 50, 25, [0.9, 0.1, 0.5, 1], 'stroke');
}, "Filling and stroking a Path2D keeps float16 precision in a display-p3 canvas");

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
  ctx.fillStyle = color(0.3, 0.5, 0.7);
  ctx.fill(new Path2D('M 10 5 h 80 v 40 h -80 Z'));
  assertPixel(ctx, 50, 25, [0.3, 0.5, 0.7, 1], 'fill');

  ctx.clearRect(0, 0, 100, 50);
  ctx.strokeStyle = color(0.9, 0.1, 0.5);
  ctx.lineWidth = 20;
  ctx.stroke(new Path2D('M 0 25 H 100'));
  assertPixel(ctx, 50, 25, [0.9, 0.1, 0.5, 1], 'stroke');
}, "Filling and stroking a Path2D keeps float16 precision in a display-p3-linear canvas");

done();
