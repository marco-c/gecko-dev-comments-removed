





















assert.sameValue((async (...[a]) => {}).length, 0, "array pattern only");
assert.sameValue((async (...{a}) => {}).length, 0, "object pattern only");
assert.sameValue((async (a, ...[b]) => {}).length, 1, "array pattern after one parameter");
assert.sameValue((async (a, ...{b}) => {}).length, 1, "object pattern after one parameter");
assert.sameValue((async (a, b, ...[c, d]) => {}).length, 2, "array pattern after two parameters");

reportCompare(0, 0);
