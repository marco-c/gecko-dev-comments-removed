









const calendar = "islamic-rgsa";

assert.throws(RangeError, () =>
  Temporal.PlainDate.from({year: 1500, month: 1, day: 1, calendar}),
  "fallback for calendar ID 'islamic-rgsa' only supported in Intl.DateTimeFormat constructor, not Temporal"
);
assert.throws(RangeError, () =>
  Temporal.PlainDate.from("1500-01-01[u-ca=islamic-rgsa]"),
  "fallback for calendar ID 'islamic-rgsa' only supported in Intl.DateTimeFormat constructor, not Temporal"
);

reportCompare(0, 0);
