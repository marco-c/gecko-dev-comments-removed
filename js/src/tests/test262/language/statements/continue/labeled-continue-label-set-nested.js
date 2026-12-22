

















var count = 0, i;
a: b: for (i = 0; i < 3; i++) {
  c: for (;;) {
    count++;
    if (i == 0) continue a;
    if (i == 1) continue b;
    break a;
  }
}
assert.sameValue(count, 3, "count");
assert.sameValue(i, 2, "i");

count = 0;
a: b: for (i = 0; i < 3; i++) {
  c: d: for (var j = 0; j < 3; j++) {
    count++;
    if (j == 1) continue a;
    continue c;
    throw new Test262Error("unreachable");
  }
}
assert.sameValue(count, 6, "continue to the first label of each of two nested label sets");

reportCompare(0, 0);
