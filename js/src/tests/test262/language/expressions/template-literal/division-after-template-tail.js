









var a = `4${0}` / 2;
assert.sameValue(a, 20, "`4${0}` / 2");

var b = `4${0}` / 2 / 1;
assert.sameValue(b, 20, "`4${0}` / 2 / 1");

var c = `${1}${2}` /3/ 4;
assert.sameValue(c, 1, "`${1}${2}` /3/ 4");

var d = (`8${""}` / 2);
assert.sameValue(d, 4, "(`8${\"\"}` / 2)");

var e = `${/a/.source}${/b/.source}`;
assert.sameValue(e, "ab", "regular expressions after TemplateHead and TemplateMiddle");

reportCompare(0, 0);
