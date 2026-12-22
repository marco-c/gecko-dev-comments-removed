









const date = new Temporal.PlainYearMonth(2000, 5, "gregory");
const result = date.toJSON();
assert.sameValue(result, "2000-05-01[u-ca=gregory]", "built-in Gregorian");

reportCompare(0, 0);
