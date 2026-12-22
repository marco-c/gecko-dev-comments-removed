



































































var returnCallCount = 0;

var underlying = {
  next() {
    return {value: 123, done: false};
  },
  
};

var inner = {
  next() {
    return {value: 456, done: false};
  },
  return() {
    returnCallCount += 1;

    
    
    assert.throws(TypeError, function() {
      it.next();
    });

    return {};
  },
};

var it = Iterator.prototype.flatMap.call(underlying, function() {
  return inner;
});


var result = it.next();
assert.sameValue(result.value, 456);
assert.sameValue(result.done, false);

assert.sameValue(returnCallCount, 0);


var result = it.return();
assert.sameValue(result.value, undefined);
assert.sameValue(result.done, true);

assert.sameValue(returnCallCount, 1);

reportCompare(0, 0);
