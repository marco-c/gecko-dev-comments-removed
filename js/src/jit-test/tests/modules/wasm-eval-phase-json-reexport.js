




let error;
try {
  await import("wasm-import-json-reexport/import-fn.wasm");
} catch (e) {
  error = e;
}
assertEq(error instanceof WebAssembly.LinkError, true);
