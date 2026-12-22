









var arrayFactories = [
  ["empty", function() { return []; }],
  ["dense", function() { return [1, 2]; }],
  ["holey", function() { return [1, , 3]; }],
  ["new Array(2)", function() { return new Array(2); }]
];

arrayFactories.forEach(function(entry) {
  var array = Object.preventExtensions(entry[1]());
  var length = array.length;
  assert.throws(TypeError, function() {
    array.push(0);
  }, entry[0] + " array: push");
  assert.sameValue(array.length, length, entry[0] + " array: length after push");
  assert.sameValue(Object.prototype.hasOwnProperty.call(array, length), false, entry[0] + " array: no element after push");
});

reportCompare(0, 0);
