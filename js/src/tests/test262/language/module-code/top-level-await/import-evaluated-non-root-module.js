


































import "./import-evaluated-non-root-module_FIXTURE.js";

const ns = await import("./import-evaluated-non-root-module_FIXTURE.js");
assert.sameValue(ns.x, 1);

$DONE();
