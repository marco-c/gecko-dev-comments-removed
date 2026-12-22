









const calendarsWithEras = [
  "buddhist",
  "coptic",
  "ethioaa",
  "ethiopic",
  "gregory",
  "hebrew",
  "indian",
  "islamic-civil",
  "islamic-tbla",
  "islamic-umalqura",
  "japanese",
  "persian",
  "roc",
];

const calendarsWithoutEras = [
  "chinese",
  "dangi",
];

calendarsWithEras.forEach((calendar) => {
  assert.throws(TypeError,
    () => Temporal.PlainYearMonth.from({ year: 2000, month: 1, era: "", calendar }),
    `missing eraYear with era present in calendar ${calendar}`);
});

calendarsWithoutEras.forEach((calendar) => {
  const result = Temporal.PlainYearMonth.from({ year: 2000, month: 1, era: "", calendar });
  assert.sameValue(result instanceof Temporal.PlainYearMonth, true, `era should be ignored for calendar ${calendar}`);
});

reportCompare(0, 0);
