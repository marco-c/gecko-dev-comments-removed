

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
