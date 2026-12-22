






















let valueGets = [];

class TestIterator extends Iterator {
  constructor(length) {
    super();
    this.count = 0;
    this.length = length;
  }
  next() {
    let n = ++this.count;
    if (n > this.length) {
      return {
        done: true,
        value: undefined,
      };
    }
    return {
      done: false,
      get value() {
        valueGets.push(n);
        return n;
      },
    };
  }
}

let iterator = new TestIterator(3).drop(2);

assert.compareArray(valueGets, []);

let result = iterator.next();
assert.sameValue(result.value, 3);
assert.sameValue(result.done, false);
assert.compareArray(valueGets, [3], "only the value of the first non-dropped result is read");


valueGets = [];
iterator = new TestIterator(2).drop(3);

result = iterator.next();
assert.sameValue(result.value, undefined);
assert.sameValue(result.done, true);
assert.compareArray(valueGets, [], "no value is read when all results are dropped");

reportCompare(0, 0);
