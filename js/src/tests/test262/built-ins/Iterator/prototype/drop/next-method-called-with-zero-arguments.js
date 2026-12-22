
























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

var it = Iterator.prototype.drop.call(underlying, 3);

assert.sameValue(counter, 0);

assert.sameValue(it.next().value, 4);
assert.sameValue(it.next(1).value, 5);
assert.sameValue(it.next(1, 2).value, 6);

assert.sameValue(counter, 6);

reportCompare(0, 0);
