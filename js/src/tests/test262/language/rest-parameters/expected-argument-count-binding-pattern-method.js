





















assert.sameValue({ m(...[a]) {} }.m.length, 0, "array pattern only");
assert.sameValue({ m(...{a}) {} }.m.length, 0, "object pattern only");
assert.sameValue({ m(a, ...[b]) {} }.m.length, 1, "array pattern after one parameter");
assert.sameValue({ m(a, ...{b}) {} }.m.length, 1, "object pattern after one parameter");
assert.sameValue({ m(a, b, ...[c, d]) {} }.m.length, 2, "array pattern after two parameters");

reportCompare(0, 0);
