

const outer = /[a-z]+/gi;
const inner = /\d+/g;
const s = "abc123def456";
var result = s.replace(outer, (m) => {
  
  const nums = (m.match(inner) || []).join("-");
  return nums ? `[${m}:${nums}]` : `[${m}]`;
});

assertEq(result, "[abc]123[def]456");

const re = /\w+/g;
result ="a b".replace(re, (m) => {
  
  re.test("zzz");
  return m.toUpperCase();
});

assertEq(result, "A B");



var big = "";
for (var i = 0; i < 100000; i++) {
  big += "w" + (i % 97) + " ";
}
var expected = big.match(/\w+/g).length;

var calls = 0;
function callback() {
  calls++;
  
  
  assertEq(String("xyz qq".match(new RegExp("q+", "g"))), "qq");
  assertEq("xyz qq".replace(new RegExp("y|q+", "g"), "#"), "x#z #");
  timeout(0.001, callback);
  return true;
}
timeout(0.001, callback);

for (var i = 0; i < 50 && calls < 10; i++) {
  assertEq(big.match(/\w+/g).length, expected);
  assertEq(big.replace(/\w+/g, "").length, expected);
}
timeout(-1);
