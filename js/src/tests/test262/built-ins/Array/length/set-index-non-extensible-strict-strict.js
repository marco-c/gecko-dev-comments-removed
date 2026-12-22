'use strict';











var arrayFactories = [
  ["empty", function() { return []; }],
  ["dense", function() { return [1, 2]; }],
  ["holey", function() { return [1, , 3]; }],
  ["new Array(2)", function() { return new Array(2); }]
];

arrayFactories.forEach(function(entry) {
  var length = entry[1]().length;
  [length, length + 4, 4294967294].forEach(function(index) {
    var label = entry[0] + " array, index " + index;
    var array = Object.preventExtensions(entry[1]());

    assert.throws(TypeError, function() {
      array[index] = 0;
    }, label);

    assert.sameValue(array.length, length, label + ": length");
    assert.sameValue(Object.prototype.hasOwnProperty.call(array, index), false, label + ": no element");
  });
});

reportCompare(0, 0);
