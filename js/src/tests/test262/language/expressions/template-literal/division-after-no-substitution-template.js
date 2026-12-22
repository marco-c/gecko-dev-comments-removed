








var a = `8` / 2;
assert.sameValue(a, 4, "`8` / 2");

var b = `8` /2/ 2;
assert.sameValue(b, 2, "`8` /2/ 2");

var c = (`8` / 2);
assert.sameValue(c, 4, "(`8` / 2)");

var d = [`8` / 2, `9` / 3];
assert.sameValue(d[0] + d[1], 7, "[`8` / 2, `9` / 3]");

var e = (`t` / 2);
assert.sameValue(e, NaN, "(`t` / 2)");

var f = `8`
/ 2;
assert.sameValue(f, 4, "`8` <LF> / 2");

reportCompare(0, 0);
