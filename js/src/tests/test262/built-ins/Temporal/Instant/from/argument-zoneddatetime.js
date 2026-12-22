
















TemporalHelpers.checkToTemporalInstantFastPath((datetime) => {
  const result = Temporal.Instant.from(datetime);
  assert.sameValue(result.epochNanoseconds, 1_000_000_000_987_654_321n, "epochNanoseconds result");
});

reportCompare(0, 0);
