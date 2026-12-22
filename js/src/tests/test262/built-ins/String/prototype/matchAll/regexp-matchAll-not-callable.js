












assert.sameValue(typeof String.prototype.matchAll, "function");

function checkNonCallable(value) {
  var regexp = /./g;
  var reads = 0;
  Object.defineProperty(regexp, Symbol.matchAll, {
    get: function() {
      reads++;
      return value;
    }
  });

  assert.throws(TypeError, function() {
    ''.matchAll(regexp);
  });
  assert.sameValue(reads, 1);
}

checkNonCallable(true);
checkNonCallable(5);
checkNonCallable('');
checkNonCallable(Symbol());

reportCompare(0, 0);
