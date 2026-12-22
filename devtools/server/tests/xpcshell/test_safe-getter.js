
function run_test() {
  const { addDebuggerToGlobal } = ChromeUtils.importESModule(
    "moz-src:///devtools/platform/jsdebugger.sys.mjs"
  );
  addDebuggerToGlobal(globalThis);
  const g = createTestGlobal("test", {
    chrome: true,
  });
  const dbg = new Debugger();
  const gw = dbg.addDebuggee(g);

  
  const completion = gw.executeInGlobal(`
    Object.defineProperty(this, "bar", {
      get: function() { return "bar"; },
      configurable: true,
      enumerable: true
    });
  `);
  assert(!("throw" in completion));

  const { XPCOMUtils } = ChromeUtils.importESModule(
    "resource://gre/modules/XPCOMUtils.sys.mjs"
  );

  
  XPCOMUtils.defineLazyScriptGetter(
    g,
    "foo",
    "chrome://global/content/viewZoomOverlay.js"
  );

  
  assert(!DevToolsUtils.hasSafeGetter(gw.getOwnPropertyDescriptor("bar")));
  assert(!DevToolsUtils.hasSafeGetter(gw.getOwnPropertyDescriptor("foo")));

  
  const obj = gw.makeDebuggeeValue(
    Cu.waiveXrays(
      Cu.Sandbox(null).eval(`
    Object.defineProperty({}, "bar", {
      get: function() { return "bar"; },
      configurable: true,
      enumerable: true
    });
  `)
    )
  );

  
  
  assert(!DevToolsUtils.hasSafeGetter(obj.getOwnPropertyDescriptor("bar")));
}
