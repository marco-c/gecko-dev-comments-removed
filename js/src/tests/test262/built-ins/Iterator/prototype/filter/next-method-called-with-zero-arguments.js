



















var counter = 0;

var underlying = {
  next() {
    assert.sameValue(arguments.length, 0);

    return {
      done: false,
      value: ++counter,
    };
  }
};

var it = Iterator.prototype.filter.call(underlying, function() {
  return true;
});

assert.sameValue(counter, 0);

assert.sameValue(it.next().value, 1);
assert.sameValue(it.next(1).value, 2);
assert.sameValue(it.next(1, 2).value, 3);

assert.sameValue(counter, 3);

reportCompare(0, 0);
