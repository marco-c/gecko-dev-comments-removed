









const date = new Temporal.PlainDateTime(1976, 11, 18, 15, 23, 0, 0, 0, 0, "gregory");
const result = date.toJSON();
assert.sameValue(result, "1976-11-18T15:23:00[u-ca=gregory]", "built-in Gregorian");

reportCompare(0, 0);
