







assert.throws(Test262Error, function () {
  asyncTest(function () {
    throw new Error("this should not be called");
  });
});

reportCompare(0, 0);
