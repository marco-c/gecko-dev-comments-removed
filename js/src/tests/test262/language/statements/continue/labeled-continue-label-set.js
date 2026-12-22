























var count, i;

count = 0;
a: b: for (i = 0; i < 3; i++) {
  count++;
  continue a;
  throw new Test262Error("unreachable");
}
assert.sameValue(count, 3, "for, continue to the first label");
assert.sameValue(i, 3, "for, continue to the first label: final i");

count = 0;
a: b: for (i = 0; i < 3; i++) {
  count++;
  continue b;
  throw new Test262Error("unreachable");
}
assert.sameValue(count, 3, "for, continue to the second label");

count = 0;
a: b: c: for (i = 0; i < 3; i++) {
  count++;
  continue b;
  throw new Test262Error("unreachable");
}
assert.sameValue(count, 3, "for, continue to the middle of three labels");

count = 0;
i = 0;
a: b: while (i < 3) {
  i++;
  count++;
  continue a;
  throw new Test262Error("unreachable");
}
assert.sameValue(count, 3, "while, continue to the first label");

count = 0;
i = 0;
a: b: do {
  i++;
  count++;
  continue a;
  throw new Test262Error("unreachable");
} while (i < 3);
assert.sameValue(count, 3, "do-while, continue to the first label");

count = 0;
a: b: for (var key in { x: 0, y: 0, z: 0 }) {
  count++;
  continue a;
  throw new Test262Error("unreachable");
}
assert.sameValue(count, 3, "for-in, continue to the first label");

count = 0;
a: b: for (var value of [0, 0, 0]) {
  count++;
  continue a;
  throw new Test262Error("unreachable");
}
assert.sameValue(count, 3, "for-of, continue to the first label");

reportCompare(0, 0);
