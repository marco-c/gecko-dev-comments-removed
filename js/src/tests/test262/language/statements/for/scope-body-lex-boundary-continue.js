























var probes = [];
for (let i = 0; i < 3; i++) {
  probes.push(function() { return i; });
  continue;
}
assert.compareArray(probes.map(function(f) { return f(); }), [0, 1, 2], "unlabelled continue");

probes = [];
label: for (let i = 0; i < 3; i++) {
  probes.push(function() { return i; });
  continue label;
}
assert.compareArray(probes.map(function(f) { return f(); }), [0, 1, 2], "labelled continue");

probes = [];
for (let i = 0; i < 2; ) {
  probes.push(function() { return i; });
  i++;
  continue;
}
assert.compareArray(probes.map(function(f) { return f(); }), [1, 2], "binding updated in the body before continue");

probes = [];
for (let i = 0; i < 3; i++) {
  try {
    probes.push(function() { return i; });
    continue;
  } finally {
    probes.push(function() { return "f" + i; });
  }
}
assert.compareArray(probes.map(function(f) { return f(); }), [0, "f0", 1, "f1", 2, "f2"], "continue in try with finally");

probes = [];
for (let i = 0; i < 4; i++) {
  if (i % 2) continue;
  probes.push(function() { return i; });
}
assert.compareArray(probes.map(function(f) { return f(); }), [0, 2], "conditional continue: skip probe");

probes = [];
for (let i = 0; i < 4; i++) {
  probes.push(function() { return i; });
  if (i % 2) continue;
}
assert.compareArray(probes.map(function(f) { return f(); }), [0, 1, 2, 3], "conditional continue: always probe");

reportCompare(0, 0);
