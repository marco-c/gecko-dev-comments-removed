






















var calls = 0;
var key = {
  toString: function () {
    calls++;
    return "k";
  }
};

var obj = Object.groupBy([1, 2], function () {
  return key;
});

assert.sameValue(calls, 2, "ToPropertyKey called once per element");
assert.compareArray(obj.k, [1, 2]);

reportCompare(0, 0);
