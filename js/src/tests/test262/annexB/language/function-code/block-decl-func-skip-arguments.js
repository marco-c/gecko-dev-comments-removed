






















































(function() {
  assert.sameValue(arguments.toString(), "[object Arguments]");
  {
    assert.sameValue(arguments(), undefined);
    function arguments() {}
    assert.sameValue(arguments(), undefined);
  }
  assert.sameValue(typeof arguments, "function");
}());


(function(x) {
  assert.sameValue(arguments.toString(), "[object Arguments]");
  {
    assert.sameValue(arguments(), undefined);
    function arguments() {}
    assert.sameValue(arguments(), undefined);
  }
  assert.sameValue(typeof arguments, "function");
}());


(function(..._) {
  assert.sameValue(arguments.toString(), "[object Arguments]");
  {
    assert.sameValue(arguments(), undefined);
    function arguments() {}
    assert.sameValue(arguments(), undefined);
  }
  assert.sameValue(typeof arguments, "function");
}());



(function(arguments) {
  assert.sameValue(typeof arguments, "number");
  {
    function arguments() {}
  }
  assert.sameValue(typeof arguments, "number");
}(1));

reportCompare(0, 0);
