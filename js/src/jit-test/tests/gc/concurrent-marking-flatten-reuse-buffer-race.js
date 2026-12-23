













const numStrings = 500;
const rounds = 3;
let sink;

let filler = [];
for (let i = 0; i < 50000; i++) {
  filler.push({a: i, b: [i]});
}

for (let round = 0; round < rounds; round++) {
  let holders = [];
  for (let i = 0; i < numStrings; i++) {
    let left = newString("left-" + round + "-" + i + "-" + "x".repeat(40),
                         {tenured: true, capacity: 200});
    let rope = newRope(left, "y".repeat(40), {nursery: false});
    holders.push({rope, left});
  }

  gczeal(0);
  gczeal("ConcurrentMarking", 10);
  gczeal("ConcurrentMarkingMutatorDelays");
  gczeal("ConcurrentMarkingMarkerDelays");

  for (let h of holders) {
    ensureLinearString(h.rope);
    sink = {};
  }

  gczeal(0);
  gc();

  for (let i = 0; i < numStrings; i++) {
    let left = "left-" + round + "-" + i + "-" + "x".repeat(40);
    assertEq(holders[i].left, left);
    assertEq(holders[i].rope, left + "y".repeat(40));
  }
}
