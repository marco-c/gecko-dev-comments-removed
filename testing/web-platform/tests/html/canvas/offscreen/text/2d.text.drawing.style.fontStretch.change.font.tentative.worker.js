




importScripts("/resources/testharness.js");
importScripts("/html/canvas/resources/canvas-tests.js");

var t = async_test("Testing that setting font updates fontStretch");
var t_pass = t.done.bind(t);
var t_fail = t.step_func(function(reason) {
    throw reason;
});
t.step(function() {

  var canvas = new OffscreenCanvas(100, 50);
  var ctx = canvas.getContext('2d');

  
  for (const stretch of ["ultra-condensed", "extra-condensed", "condensed",
                         "semi-condensed", "normal", "semi-expanded",
                         "expanded", "extra-expanded", "ultra-expanded"]) {
    ctx.font = stretch + " 10px sans-serif";
    _assertSame(ctx.fontStretch, stretch, "ctx.fontStretch", "stretch");
  }
  t.done();
});
done();
