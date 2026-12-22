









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
    () => Temporal.PlainDateTime.from({ year: 2000, month: 1, day: 1, era: "", calendar }),
    `missing eraYear with era present in calendar ${calendar}`);
});

calendarsWithoutEras.forEach((calendar) => {
  const result = Temporal.PlainDateTime.from({ year: 2000, month: 1, day: 1, era: "", calendar });
  assert.sameValue(result instanceof Temporal.PlainDateTime, true, `era should be ignored for calendar ${calendar}`);
});

reportCompare(0, 0);
