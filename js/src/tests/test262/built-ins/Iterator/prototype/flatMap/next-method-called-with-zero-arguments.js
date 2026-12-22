






















var counter = 0;
var innerCounter = 0;

var underlying = {
  next() {
    assert.sameValue(arguments.length, 0);

    return {
      done: false,
      value: ++counter,
    };
  }
};

var inner = {
  [Symbol.iterator]() {
    return this;
  },
  next() {
    assert.sameValue(arguments.length, 0);

    return {
      done: false,
      value: ++innerCounter,
    };
  }
};

var it = Iterator.prototype.flatMap.call(underlying, function(v) {
  return inner;
});

assert.sameValue(counter, 0);
assert.sameValue(innerCounter, 0);

assert.sameValue(it.next().value, 1);
assert.sameValue(it.next(1).value, 2);
assert.sameValue(it.next(1, 2).value, 3);

assert.sameValue(counter, 1);
assert.sameValue(innerCounter, 3);

reportCompare(0, 0);
