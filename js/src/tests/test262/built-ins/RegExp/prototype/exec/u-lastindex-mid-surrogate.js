


















var re = /./gu;
var str = '\uD83D\uDE00';

re.lastIndex = 1;
var result = re.exec(str);

assert.notSameValue(result, null, 'exec should match the surrogate pair');
assert.sameValue(result[0], str, 'match is the whole pair');
assert.sameValue(result.index, 0, 'index points at the pair start');
assert.sameValue(re.lastIndex, 2, 'lastIndex points after the pair');

var re2 = /./gu;
var str2 = '\uD83D\uDE00\uD83D\uDE01';

re2.lastIndex = 3;
var result2 = re2.exec(str2);

assert.notSameValue(result2, null, 'exec should match second pair');
assert.sameValue(result2[0], '\uD83D\uDE01', 'match is the whole pair');
assert.sameValue(result2.index, 2, 'index points at the pair start');
assert.sameValue(re2.lastIndex, 4, 'lastIndex points after the pair');

reportCompare(0, 0);
