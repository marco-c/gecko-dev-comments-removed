










var assertions = ["\\A", "\\z", "\\Z"];
var quantifiers = ["*", "+", "?", "{1}", "{1,}", "{1,2}", "*?", "+?", "??", "{1}?", "{1,}?", "{1,2}?"];

for (var i = 0; i < assertions.length; i++) {
  for (var j = 0; j < quantifiers.length; j++) {
    var source = assertions[i] + quantifiers[j];
    assert.throws(SyntaxError, function() {
      new RegExp(source, "v");
    }, "Expected " + source + " to be a SyntaxError in v-mode RegExp");
  }
}

reportCompare(0, 0);
