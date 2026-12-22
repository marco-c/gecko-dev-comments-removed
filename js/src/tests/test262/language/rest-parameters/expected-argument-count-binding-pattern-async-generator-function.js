





















assert.sameValue((async function*(...[a]) {}).length, 0, "expression, array pattern only");
assert.sameValue((async function*(...{a}) {}).length, 0, "expression, object pattern only");
assert.sameValue((async function*(a, ...[b]) {}).length, 1, "expression, array pattern after one parameter");
assert.sameValue((async function*(a, ...{b}) {}).length, 1, "expression, object pattern after one parameter");
assert.sameValue((async function*(a, b, ...[c, d]) {}).length, 2, "expression, array pattern after two parameters");
assert.sameValue({ async *m(...[a]) {} }.m.length, 0, "method, array pattern only");
assert.sameValue({ async *m(...{a}) {} }.m.length, 0, "method, object pattern only");
assert.sameValue({ async *m(a, ...[b]) {} }.m.length, 1, "method, array pattern after one parameter");
assert.sameValue({ async *m(a, ...{b}) {} }.m.length, 1, "method, object pattern after one parameter");
assert.sameValue({ async *m(a, b, ...[c, d]) {} }.m.length, 2, "method, array pattern after two parameters");

reportCompare(0, 0);
