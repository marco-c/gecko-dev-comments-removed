
'use strict';




const largeSize = 2 ** 31;

function allocate(allocatePart) {
  try {
    return allocatePart();
  } catch (e) {
    assert_implements_optional(false, `Could not allocate the part: ${e.name}`);
  }
}

function assertSizeOrRangeError(construct, expectedSize) {
  let blob;
  try {
    blob = construct();
  } catch (e) {
    assert_equals(e.constructor, RangeError, `Expected a RangeError, got ${e.name}`);
    return;
  }
  assert_equals(blob.size, expectedSize);
}

let buffer;
function largeBuffer() {
  if (!buffer)
    buffer = allocate(() => new ArrayBuffer(largeSize));
  return buffer;
}

test(() => {
  const part = largeBuffer();
  assertSizeOrRangeError(() => new Blob([part]), largeSize);
}, 'ArrayBuffer part');

test(() => {
  const part = new Uint8Array(largeBuffer());
  assertSizeOrRangeError(() => new Blob([part]), largeSize);
}, 'ArrayBufferView part');

test(() => {
  
  const part = allocate(() => '\xe9'.repeat(largeSize / 2));
  assertSizeOrRangeError(() => new Blob([part]), largeSize);
}, 'String part');

test(() => {
  const part = new Uint8Array(largeBuffer(), 1);
  assertSizeOrRangeError(() => new Blob(['x', part]), largeSize);
}, 'Parts that are only too large together');

test(() => {
  const part = largeBuffer();
  assertSizeOrRangeError(() => new File([part], 'file.bin'), largeSize);
}, 'File with an ArrayBuffer part');
