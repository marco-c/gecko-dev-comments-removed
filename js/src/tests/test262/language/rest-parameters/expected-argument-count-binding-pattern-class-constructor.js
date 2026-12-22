





















assert.sameValue(class { constructor(...[a]) {} }.length, 0, "array pattern only");
assert.sameValue(class { constructor(...{a}) {} }.length, 0, "object pattern only");
assert.sameValue(class { constructor(a, ...[b]) {} }.length, 1, "array pattern after one parameter");
assert.sameValue(class { constructor(a, ...{b}) {} }.length, 1, "object pattern after one parameter");
assert.sameValue(class { constructor(a, b, ...[c, d]) {} }.length, 2, "array pattern after two parameters");

reportCompare(0, 0);
