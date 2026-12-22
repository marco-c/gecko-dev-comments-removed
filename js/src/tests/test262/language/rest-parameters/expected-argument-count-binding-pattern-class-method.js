





















assert.sameValue(class { m(...[a]) {} }.prototype.m.length, 0, "array pattern only");
assert.sameValue(class { m(...{a}) {} }.prototype.m.length, 0, "object pattern only");
assert.sameValue(class { m(a, ...[b]) {} }.prototype.m.length, 1, "array pattern after one parameter");
assert.sameValue(class { m(a, ...{b}) {} }.prototype.m.length, 1, "object pattern after one parameter");
assert.sameValue(class { m(a, b, ...[c, d]) {} }.prototype.m.length, 2, "array pattern after two parameters");
assert.sameValue(class { static m(...[a]) {} }.m.length, 0, "static, array pattern only");
assert.sameValue(class { static m(...{a}) {} }.m.length, 0, "static, object pattern only");
assert.sameValue(class { static m(a, ...[b]) {} }.m.length, 1, "static, array pattern after one parameter");
assert.sameValue(class { static m(a, ...{b}) {} }.m.length, 1, "static, object pattern after one parameter");
assert.sameValue(class { static m(a, b, ...[c, d]) {} }.m.length, 2, "static, array pattern after two parameters");

reportCompare(0, 0);
