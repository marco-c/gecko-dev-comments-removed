









const calendar = "islamic";

assert.throws(RangeError, () =>
  Temporal.PlainDateTime.from({year: 1500, month: 1, day: 1, calendar}),
  "fallback for calendar ID 'islamic' only supported in Intl.DateTimeFormat constructor, not Temporal"
);
assert.throws(RangeError, () =>
  Temporal.PlainDateTime.from("1500-01-01T00:00:00[u-ca=islamic]"),
  "fallback for calendar ID 'islamic' only supported in Intl.DateTimeFormat constructor, not Temporal"
);

reportCompare(0, 0);
