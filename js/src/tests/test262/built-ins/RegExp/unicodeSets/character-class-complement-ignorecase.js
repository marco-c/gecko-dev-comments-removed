








assert.sameValue(/[^\p{ASCII}]/iv.test("ſ"), false, "U+017F LATIN SMALL LETTER LONG S folds to s");
assert.sameValue(/[^\p{ASCII}]/iv.test("K"), false, "U+212A KELVIN SIGN folds to k");
assert.sameValue(/[^\p{ASCII}]/iv.test("S"), false, "S folds to s");
assert.sameValue(/[^\p{ASCII}]/iv.test("k"), false, "k is ASCII");

assert.sameValue(/[^\p{ASCII}]/iv.test("é"), true, "U+00E9 is not ASCII");
assert.sameValue(/[^\p{ASCII}]/iv.test("É"), true, "U+00C9 folds to U+00E9, which is not ASCII");

reportCompare(0, 0);
