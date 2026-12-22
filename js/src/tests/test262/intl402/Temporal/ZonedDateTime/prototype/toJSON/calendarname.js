









const date = new Temporal.ZonedDateTime(3661_987_654_321n, "UTC", "gregory");
const result = date.toJSON();
assert.sameValue(result, "1970-01-01T01:01:01.987654321+00:00[UTC][u-ca=gregory]", "built-in Gregorian");

reportCompare(0, 0);
