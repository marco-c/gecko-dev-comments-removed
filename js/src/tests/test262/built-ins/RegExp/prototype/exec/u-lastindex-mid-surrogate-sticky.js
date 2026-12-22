









var re = /./uy;
var str = '\uD83D\uDE00';

re.lastIndex = 1;
var result = re.exec(str);

assert.notSameValue(result, null, 'exec should match');
assert.sameValue(result[0], str, 'match is the whole pair');
assert.sameValue(result.index, 0, 'index points at the pair start');
assert.sameValue(re.lastIndex, 2, 'lastIndex points after the pair');

reportCompare(0, 0);
