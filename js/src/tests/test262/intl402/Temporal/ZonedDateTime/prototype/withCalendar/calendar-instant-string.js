









const instance = Temporal.ZonedDateTime.from({ year: 1976, month: 11, day: 18, timeZone: "UTC" });

const calendars = [
  "buddhist",
  "chinese",
  "coptic",
  "dangi",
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

calendars.forEach((cal) => {
  const str = `2000-10-11T11:30Z[u-ca=${cal}]`;
  const result = instance.withCalendar(str);
  assert.sameValue(result.calendarId, cal, `Calendar created from string "${str}"`);
});

reportCompare(0, 0);
