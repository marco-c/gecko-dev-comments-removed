









const date = new Temporal.PlainDate(2000, 5, 2, "gregory");
const result = date.toJSON();
assert.sameValue(result, "2000-05-02[u-ca=gregory]", "built-in Gregorian");

reportCompare(0, 0);
