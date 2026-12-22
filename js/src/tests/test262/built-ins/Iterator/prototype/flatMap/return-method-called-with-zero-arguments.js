



































var counter = 0;
var innerCounter = 0;

var underlying = {
  next() {
    return {
      done: false,
      value: 0,
    };
  },
  return() {
    assert.sameValue(arguments.length, 0);

    counter += 1;
    return {};
  }
};

var inner = {
  [Symbol.iterator]() {
    return this;
  },
  next() {
    return {
      done: false,
      value: 0,
    };
  },
  return() {
    assert.sameValue(arguments.length, 0);

    innerCounter += 1;
    return {};
  }
};

function mapToInner() {
  return inner;
}


{
  var it = Iterator.prototype.flatMap.call(underlying, mapToInner);

  assert.sameValue(counter, 0);
  assert.sameValue(innerCounter, 0);
  it.return();
  assert.sameValue(counter, 1);
  assert.sameValue(innerCounter, 0);
}

{
  var it = Iterator.prototype.flatMap.call(underlying, mapToInner);

  assert.sameValue(counter, 1);
  assert.sameValue(innerCounter, 0);
  it.return(1);
  assert.sameValue(counter, 2);
  assert.sameValue(innerCounter, 0);
}

{
  var it = Iterator.prototype.flatMap.call(underlying, mapToInner);

  assert.sameValue(counter, 2);
  assert.sameValue(innerCounter, 0);
  it.return(1, 2);
  assert.sameValue(counter, 3);
  assert.sameValue(innerCounter, 0);
}


{
  var it = Iterator.prototype.flatMap.call(underlying, mapToInner);
  it.next();

  assert.sameValue(counter, 3);
  assert.sameValue(innerCounter, 0);
  it.return();
  assert.sameValue(counter, 4);
  assert.sameValue(innerCounter, 1);
}

{
  var it = Iterator.prototype.flatMap.call(underlying, mapToInner);
  it.next();

  assert.sameValue(counter, 4);
  assert.sameValue(innerCounter, 1);
  it.return(1);
  assert.sameValue(counter, 5);
  assert.sameValue(innerCounter, 2);
}

{
  var it = Iterator.prototype.flatMap.call(underlying, mapToInner);
  it.next();

  assert.sameValue(counter, 5);
  assert.sameValue(innerCounter, 2);
  it.return(1, 2);
  assert.sameValue(counter, 6);
  assert.sameValue(innerCounter, 3);
}

reportCompare(0, 0);
