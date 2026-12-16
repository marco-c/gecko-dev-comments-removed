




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
  
  
  const cases = [
    {operation: 'source-over', destination: [0.2, 0.4, 0.6], source: [0.4, 0.6, 0.8], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'lighter', destination: [0.1, 0.2, 0.3], source: [0.2, 0.3, 0.4], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'multiply', destination: [0.5, 0.625, 0.875], source: [0.6, 0.8, 0.8], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'copy', destination: [0.2, 0.4, 0.6], source: [0.3, 0.5, 0.7], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 0.5]},
  ];
  for (const {operation, destination, source, alpha, expected} of cases) {
    ctx.globalCompositeOperation = 'source-over';
    ctx.globalAlpha = 1;
    ctx.clearRect(0, 0, 100, 50);
    ctx.fillStyle = color(...destination);
    ctx.fillRect(0, 0, 100, 50);
    ctx.globalCompositeOperation = operation;
    ctx.globalAlpha = alpha;
    ctx.fillStyle = color(...source);
    ctx.fillRect(0, 0, 100, 50);
    assertPixel(ctx, 50, 25, expected, operation);
  }
}, "Compositing and blending keep float16 precision in a srgb canvas");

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
  
  
  const cases = [
    {operation: 'source-over', destination: [0.2, 0.4, 0.6], source: [0.4, 0.6, 0.8], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'lighter', destination: [0.1, 0.2, 0.3], source: [0.2, 0.3, 0.4], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'multiply', destination: [0.5, 0.625, 0.875], source: [0.6, 0.8, 0.8], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'copy', destination: [0.2, 0.4, 0.6], source: [0.3, 0.5, 0.7], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 0.5]},
  ];
  for (const {operation, destination, source, alpha, expected} of cases) {
    ctx.globalCompositeOperation = 'source-over';
    ctx.globalAlpha = 1;
    ctx.clearRect(0, 0, 100, 50);
    ctx.fillStyle = color(...destination);
    ctx.fillRect(0, 0, 100, 50);
    ctx.globalCompositeOperation = operation;
    ctx.globalAlpha = alpha;
    ctx.fillStyle = color(...source);
    ctx.fillRect(0, 0, 100, 50);
    assertPixel(ctx, 50, 25, expected, operation);
  }
}, "Compositing and blending keep float16 precision in a srgb-linear canvas");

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
  
  
  const cases = [
    {operation: 'source-over', destination: [0.2, 0.4, 0.6], source: [0.4, 0.6, 0.8], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'lighter', destination: [0.1, 0.2, 0.3], source: [0.2, 0.3, 0.4], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'multiply', destination: [0.5, 0.625, 0.875], source: [0.6, 0.8, 0.8], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'copy', destination: [0.2, 0.4, 0.6], source: [0.3, 0.5, 0.7], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 0.5]},
  ];
  for (const {operation, destination, source, alpha, expected} of cases) {
    ctx.globalCompositeOperation = 'source-over';
    ctx.globalAlpha = 1;
    ctx.clearRect(0, 0, 100, 50);
    ctx.fillStyle = color(...destination);
    ctx.fillRect(0, 0, 100, 50);
    ctx.globalCompositeOperation = operation;
    ctx.globalAlpha = alpha;
    ctx.fillStyle = color(...source);
    ctx.fillRect(0, 0, 100, 50);
    assertPixel(ctx, 50, 25, expected, operation);
  }
}, "Compositing and blending keep float16 precision in a display-p3 canvas");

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
  
  
  const cases = [
    {operation: 'source-over', destination: [0.2, 0.4, 0.6], source: [0.4, 0.6, 0.8], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'lighter', destination: [0.1, 0.2, 0.3], source: [0.2, 0.3, 0.4], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'multiply', destination: [0.5, 0.625, 0.875], source: [0.6, 0.8, 0.8], alpha: 1,
     expected: [0.3, 0.5, 0.7, 1]},
    {operation: 'copy', destination: [0.2, 0.4, 0.6], source: [0.3, 0.5, 0.7], alpha: 0.5,
     expected: [0.3, 0.5, 0.7, 0.5]},
  ];
  for (const {operation, destination, source, alpha, expected} of cases) {
    ctx.globalCompositeOperation = 'source-over';
    ctx.globalAlpha = 1;
    ctx.clearRect(0, 0, 100, 50);
    ctx.fillStyle = color(...destination);
    ctx.fillRect(0, 0, 100, 50);
    ctx.globalCompositeOperation = operation;
    ctx.globalAlpha = alpha;
    ctx.fillStyle = color(...source);
    ctx.fillRect(0, 0, 100, 50);
    assertPixel(ctx, 50, 25, expected, operation);
  }
}, "Compositing and blending keep float16 precision in a display-p3-linear canvas");

done();
