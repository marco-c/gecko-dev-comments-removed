






















var probes = [];
outer: for (let i = 0; i < 3; i++) {
  for (let j = 0; j < 3; j++) {
    if (j > i) continue outer;
    probes.push(function() { return i + ":" + j; });
  }
}
assert.compareArray(
  probes.map(function(f) { return f(); }),
  ["0:0", "1:0", "1:1", "2:0", "2:1", "2:2"]
);

reportCompare(0, 0);
