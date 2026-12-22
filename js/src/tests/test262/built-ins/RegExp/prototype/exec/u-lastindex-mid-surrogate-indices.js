











var re = /(.)/gud;
var str = '\uD83D\uDE00';

re.lastIndex = 1;
var result = re.exec(str);

assert.notSameValue(result, null, 'exec should match');
assert.sameValue(result.index, 0);
assert.sameValue(result.indices.length, 2);
assert.compareArray(result.indices[0], [0, 2], 'full match indices span the pair');
assert.compareArray(result.indices[1], [0, 2], 'capture indices span the pair');

reportCompare(0, 0);
