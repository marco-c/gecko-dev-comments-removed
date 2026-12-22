





















function f0(...[a]) {}
function f1(...{a}) {}
function f2(a, ...[b]) {}
function f3(a, ...{b}) {}
function f4(a, b, ...[c, d]) {}

assert.sameValue(f0.length, 0, "array pattern only");
assert.sameValue(f1.length, 0, "object pattern only");
assert.sameValue(f2.length, 1, "array pattern after one parameter");
assert.sameValue(f3.length, 1, "object pattern after one parameter");
assert.sameValue(f4.length, 2, "array pattern after two parameters");

reportCompare(0, 0);
