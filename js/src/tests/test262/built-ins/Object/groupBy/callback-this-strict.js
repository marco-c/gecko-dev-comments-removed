'use strict';



















var calls = 0;

Object.groupBy([1, 2], function () {
  calls++;
  assert.sameValue(this, undefined, "this value");
  return null;
});

assert.sameValue(calls, 2, "called for both elements");

reportCompare(0, 0);
