








var returnCalls = 0;
var iterable = {};
iterable[Symbol.iterator] = function () {
  return {
    next: function () {
      return { value: 1, done: false };
    },
    return: function () {
      returnCalls++;
      return {};
    }
  };
};

assert.throws(Test262Error, function () {
  Object.groupBy(iterable, function () {
    return {
      toString: function () {
        throw new Test262Error();
      }
    };
  });
});

assert.sameValue(returnCalls, 1, "iterator closed");

reportCompare(0, 0);
