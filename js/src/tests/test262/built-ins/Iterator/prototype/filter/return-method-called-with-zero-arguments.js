































var counter = 0;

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

function truePredicate() {
  return true;
}


{
  var it = Iterator.prototype.filter.call(underlying, truePredicate);

  assert.sameValue(counter, 0);
  it.return();
  assert.sameValue(counter, 1);
}

{
  var it = Iterator.prototype.filter.call(underlying, truePredicate);

  assert.sameValue(counter, 1);
  it.return(1);
  assert.sameValue(counter, 2);
}

{
  var it = Iterator.prototype.filter.call(underlying, truePredicate);

  assert.sameValue(counter, 2);
  it.return(1, 2);
  assert.sameValue(counter, 3);
}


{
  var it = Iterator.prototype.filter.call(underlying, truePredicate);
  it.next();

  assert.sameValue(counter, 3);
  it.return();
  assert.sameValue(counter, 4);
}

{
  var it = Iterator.prototype.filter.call(underlying, truePredicate);
  it.next();

  assert.sameValue(counter, 4);
  it.return(1);
  assert.sameValue(counter, 5);
}

{
  var it = Iterator.prototype.filter.call(underlying, truePredicate);
  it.next();

  assert.sameValue(counter, 5);
  it.return(1, 2);
  assert.sameValue(counter, 6);
}

reportCompare(0, 0);
