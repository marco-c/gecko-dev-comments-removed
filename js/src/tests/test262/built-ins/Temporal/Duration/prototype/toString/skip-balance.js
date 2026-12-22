










const tests = [
  [new Temporal.Duration(0, 0, 0, 0, 1, 120), "PT1H120M", "PT1H120M0.000000000S"],
  [new Temporal.Duration(0, 0, 0, 0, 0, 1, 90), "PT1M90S", "PT1M90.000000000S"],
  [new Temporal.Duration(0, 0, 0, 0, 0, 1, 59, 1000), "PT1M60S", "PT1M60.000000000S"],
  [new Temporal.Duration(0, 0, 0, 1, 24), "P1DT24H", "P1DT24H0.000000000S"],
  [new Temporal.Duration(0, 0, 0, 1, 23, 59, 59, 999, 999, 1000), "P1DT23H59M60S", "P1DT23H59M60.000000000S"],
  [new Temporal.Duration(0, 0, 0, 0, -1, -120), "-PT1H120M", "-PT1H120M0.000000000S"],
];

for (const [duration, unbalancedAuto, unbalancedFull] of tests) {
  assert.sameValue(
    duration.toString(),
    unbalancedAuto,
    `${unbalancedAuto} should not be balanced with no arguments`,
  );

  assert.sameValue(
    duration.toString({ fractionalSecondDigits: 9 }),
    unbalancedFull,
    `${unbalancedAuto} should not be balanced with fractionalSecondDigits: 9`,
  );

  assert.sameValue(
    duration.toString({ smallestUnit: "nanoseconds" }),
    unbalancedFull,
    `${unbalancedAuto} should not be balanced with smallestUnit: nanoseconds`,
  );
}

reportCompare(0, 0);
