




importScripts("/resources/testharness.js");
importScripts("/html/canvas/resources/canvas-tests.js");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d');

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
  const values = [0.3, 0.5, 0.7, 1, 2, -0.5, 0.25, 0.5];
  const original = new ImageData(new Float16Array(values), 2, 1,
                                 {colorSpace, pixelFormat: 'rgba-float16'});
  const clone = structuredClone(original);
  _assertDifferent(clone, original, "clone", "original");
  _assertSame(clone.pixelFormat, 'rgba-float16', "clone.pixelFormat", "'rgba-float16'");
  _assertSame(clone.colorSpace, colorSpace, "clone.colorSpace", "colorSpace");
  _assertSame(clone.width, 2, "clone.width", "2");
  _assertSame(clone.height, 1, "clone.height", "1");
  _assert(clone.data instanceof Float16Array, "clone.data instanceof Float16Array");
  _assertDifferent(clone.data, original.data, "clone.data", "original.data");
  assert_array_equals(Array.from(clone.data), Array.from(original.data), 'data');
}, "Structured cloning keeps the pixelFormat and data of srgb rgba-float16 ImageData");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d');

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
  const values = [0.3, 0.5, 0.7, 1, 2, -0.5, 0.25, 0.5];
  const original = new ImageData(new Float16Array(values), 2, 1,
                                 {colorSpace, pixelFormat: 'rgba-float16'});
  const clone = structuredClone(original);
  _assertDifferent(clone, original, "clone", "original");
  _assertSame(clone.pixelFormat, 'rgba-float16', "clone.pixelFormat", "'rgba-float16'");
  _assertSame(clone.colorSpace, colorSpace, "clone.colorSpace", "colorSpace");
  _assertSame(clone.width, 2, "clone.width", "2");
  _assertSame(clone.height, 1, "clone.height", "1");
  _assert(clone.data instanceof Float16Array, "clone.data instanceof Float16Array");
  _assertDifferent(clone.data, original.data, "clone.data", "original.data");
  assert_array_equals(Array.from(clone.data), Array.from(original.data), 'data');
}, "Structured cloning keeps the pixelFormat and data of srgb-linear rgba-float16 ImageData");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d');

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
  const values = [0.3, 0.5, 0.7, 1, 2, -0.5, 0.25, 0.5];
  const original = new ImageData(new Float16Array(values), 2, 1,
                                 {colorSpace, pixelFormat: 'rgba-float16'});
  const clone = structuredClone(original);
  _assertDifferent(clone, original, "clone", "original");
  _assertSame(clone.pixelFormat, 'rgba-float16', "clone.pixelFormat", "'rgba-float16'");
  _assertSame(clone.colorSpace, colorSpace, "clone.colorSpace", "colorSpace");
  _assertSame(clone.width, 2, "clone.width", "2");
  _assertSame(clone.height, 1, "clone.height", "1");
  _assert(clone.data instanceof Float16Array, "clone.data instanceof Float16Array");
  _assertDifferent(clone.data, original.data, "clone.data", "original.data");
  assert_array_equals(Array.from(clone.data), Array.from(original.data), 'data');
}, "Structured cloning keeps the pixelFormat and data of display-p3 rgba-float16 ImageData");

test(t => {
  const canvas = new OffscreenCanvas(100, 50);
  const ctx = canvas.getContext('2d');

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
  const values = [0.3, 0.5, 0.7, 1, 2, -0.5, 0.25, 0.5];
  const original = new ImageData(new Float16Array(values), 2, 1,
                                 {colorSpace, pixelFormat: 'rgba-float16'});
  const clone = structuredClone(original);
  _assertDifferent(clone, original, "clone", "original");
  _assertSame(clone.pixelFormat, 'rgba-float16', "clone.pixelFormat", "'rgba-float16'");
  _assertSame(clone.colorSpace, colorSpace, "clone.colorSpace", "colorSpace");
  _assertSame(clone.width, 2, "clone.width", "2");
  _assertSame(clone.height, 1, "clone.height", "1");
  _assert(clone.data instanceof Float16Array, "clone.data instanceof Float16Array");
  _assertDifferent(clone.data, original.data, "clone.data", "original.data");
  assert_array_equals(Array.from(clone.data), Array.from(original.data), 'data');
}, "Structured cloning keeps the pixelFormat and data of display-p3-linear rgba-float16 ImageData");

done();
