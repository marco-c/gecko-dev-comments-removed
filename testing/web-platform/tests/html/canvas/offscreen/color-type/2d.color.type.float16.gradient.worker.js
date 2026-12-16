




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
  
  
  const start = 0.5;
  const end = 0.52;
  function checkRamp(label, values) {
    for (let i = 1; i < values.length; ++i)
      assert_greater_than_equal(values[i], values[i - 1], `${label}: value ${i} is not decreasing`);
    assert_approx_equals(values[0], start, 0.002, `${label}: first value`);
    assert_approx_equals(values[values.length - 1], end, 0.002, `${label}: last value`);
    assert_greater_than_equal(new Set(values).size, 20, `${label}: number of distinct values`);
  }
  function addStops(gradient) {
    gradient.addColorStop(0, color(start, start, start));
    gradient.addColorStop(1, color(end, end, end));
    return gradient;
  }

  ctx.fillStyle = addStops(ctx.createLinearGradient(0, 0, 100, 0));
  ctx.fillRect(0, 0, 100, 50);
  let data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('linear gradient', Array.from({length: 100}, (_, x) => data[4 * x]));

  ctx.clearRect(0, 0, 100, 50);
  ctx.fillStyle = addStops(ctx.createRadialGradient(0, 25, 0, 0, 25, 100));
  ctx.fillRect(0, 0, 100, 50);
  data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('radial gradient', Array.from({length: 100}, (_, x) => data[4 * x]));
}, "Gradients keep float16 precision in a srgb canvas");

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
  
  
  const start = 0.5;
  const end = 0.52;
  function checkRamp(label, values) {
    for (let i = 1; i < values.length; ++i)
      assert_greater_than_equal(values[i], values[i - 1], `${label}: value ${i} is not decreasing`);
    assert_approx_equals(values[0], start, 0.002, `${label}: first value`);
    assert_approx_equals(values[values.length - 1], end, 0.002, `${label}: last value`);
    assert_greater_than_equal(new Set(values).size, 20, `${label}: number of distinct values`);
  }
  function addStops(gradient) {
    gradient.addColorStop(0, color(start, start, start));
    gradient.addColorStop(1, color(end, end, end));
    return gradient;
  }

  ctx.fillStyle = addStops(ctx.createLinearGradient(0, 0, 100, 0));
  ctx.fillRect(0, 0, 100, 50);
  let data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('linear gradient', Array.from({length: 100}, (_, x) => data[4 * x]));

  ctx.clearRect(0, 0, 100, 50);
  ctx.fillStyle = addStops(ctx.createRadialGradient(0, 25, 0, 0, 25, 100));
  ctx.fillRect(0, 0, 100, 50);
  data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('radial gradient', Array.from({length: 100}, (_, x) => data[4 * x]));
}, "Gradients keep float16 precision in a srgb-linear canvas");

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
  
  
  const start = 0.5;
  const end = 0.52;
  function checkRamp(label, values) {
    for (let i = 1; i < values.length; ++i)
      assert_greater_than_equal(values[i], values[i - 1], `${label}: value ${i} is not decreasing`);
    assert_approx_equals(values[0], start, 0.002, `${label}: first value`);
    assert_approx_equals(values[values.length - 1], end, 0.002, `${label}: last value`);
    assert_greater_than_equal(new Set(values).size, 20, `${label}: number of distinct values`);
  }
  function addStops(gradient) {
    gradient.addColorStop(0, color(start, start, start));
    gradient.addColorStop(1, color(end, end, end));
    return gradient;
  }

  ctx.fillStyle = addStops(ctx.createLinearGradient(0, 0, 100, 0));
  ctx.fillRect(0, 0, 100, 50);
  let data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('linear gradient', Array.from({length: 100}, (_, x) => data[4 * x]));

  ctx.clearRect(0, 0, 100, 50);
  ctx.fillStyle = addStops(ctx.createRadialGradient(0, 25, 0, 0, 25, 100));
  ctx.fillRect(0, 0, 100, 50);
  data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('radial gradient', Array.from({length: 100}, (_, x) => data[4 * x]));
}, "Gradients keep float16 precision in a display-p3 canvas");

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
  
  
  const start = 0.5;
  const end = 0.52;
  function checkRamp(label, values) {
    for (let i = 1; i < values.length; ++i)
      assert_greater_than_equal(values[i], values[i - 1], `${label}: value ${i} is not decreasing`);
    assert_approx_equals(values[0], start, 0.002, `${label}: first value`);
    assert_approx_equals(values[values.length - 1], end, 0.002, `${label}: last value`);
    assert_greater_than_equal(new Set(values).size, 20, `${label}: number of distinct values`);
  }
  function addStops(gradient) {
    gradient.addColorStop(0, color(start, start, start));
    gradient.addColorStop(1, color(end, end, end));
    return gradient;
  }

  ctx.fillStyle = addStops(ctx.createLinearGradient(0, 0, 100, 0));
  ctx.fillRect(0, 0, 100, 50);
  let data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('linear gradient', Array.from({length: 100}, (_, x) => data[4 * x]));

  ctx.clearRect(0, 0, 100, 50);
  ctx.fillStyle = addStops(ctx.createRadialGradient(0, 25, 0, 0, 25, 100));
  ctx.fillRect(0, 0, 100, 50);
  data = ctx.getImageData(0, 25, 100, 1, {pixelFormat: 'rgba-float16'}).data;
  checkRamp('radial gradient', Array.from({length: 100}, (_, x) => data[4 * x]));
}, "Gradients keep float16 precision in a display-p3-linear canvas");

done();
