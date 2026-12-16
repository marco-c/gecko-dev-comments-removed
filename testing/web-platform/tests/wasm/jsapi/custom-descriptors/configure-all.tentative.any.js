


function addConfigureAll(builder) {
  builder.$prototypesTypeIndex = builder.addArray(kWasmExternRef, true, kNoSuperType, true);
  builder.$methodsTypeIndex = builder.addArray(kWasmFuncRef, true, kNoSuperType, true);
  builder.$dataTypeIndex = builder.addArray(kWasmI8, true, kNoSuperType, true);
  builder.$configureAllTypeIndex = builder.addType({
    params: [wasmRefNullType(builder.$prototypesTypeIndex),
             wasmRefNullType(builder.$methodsTypeIndex),
             wasmRefNullType(builder.$dataTypeIndex),
             kWasmExternRef],
    results: []
  });
  builder.$configureAllFuncIndex = builder.addImport("wasm:js-prototypes",
                                                  "configureAll",
                                                  builder.$configureAllTypeIndex);
}

function asWasmFunction(f, sig) {
  const builder = new WasmModuleBuilder();
  const importIndex = builder.addImport("f", "f", sig);
  builder.addExport("f", importIndex);
  return builder.instantiate({ f: { f } }).exports.f;
}

let stringToBytes;

let makeProtosArray;
let makeMethodsArray;
let makeDataArray;
let configureAll;

let makeStructWithProto;
let getStructCount;
let setStructCount;

setup(() => {
  
  const builder = new WasmModuleBuilder();
  addConfigureAll(builder);

  const refPrototypes = wasmRefNullType(builder.$prototypesTypeIndex);
  const refMethods = wasmRefNullType(builder.$methodsTypeIndex);
  const refData = wasmRefNullType(builder.$dataTypeIndex);

  builder.startRecGroup();
  const descTypeIndex = builder.nextTypeIndex() + 1;
  const structTypeIndex = builder.addStruct({
    descriptor: descTypeIndex,
    fields: [makeField(kWasmI32, true)],
  });
  builder.addStruct({
    describes: structTypeIndex,
    fields: [makeField(kWasmExternRef, false)],
  });
  builder.endRecGroup();

  const refStruct = wasmRefNullType(structTypeIndex);

  builder
    .addFunction("makeProtosArray", makeSig([kWasmI32], [refPrototypes]))
    .addBody([
      kExprLocalGet, 0,
      ...GCInstr(kExprArrayNewDefault), builder.$prototypesTypeIndex,
    ])
    .exportFunc();

  builder
    .addFunction("setProto", makeSig([refPrototypes, kWasmI32, kWasmExternRef], []))
    .addBody([
      kExprLocalGet, 0,
      kExprLocalGet, 1,
      kExprLocalGet, 2,
      ...GCInstr(kExprArraySet), builder.$prototypesTypeIndex,
    ])
    .exportFunc();

  builder
    .addFunction("makeMethodsArray", makeSig([kWasmI32], [refMethods]))
    .addBody([
      kExprLocalGet, 0,
      ...GCInstr(kExprArrayNewDefault), builder.$methodsTypeIndex,
    ])
    .exportFunc();

  builder
    .addFunction("setMethod", makeSig([refMethods, kWasmI32, kWasmFuncRef], []))
    .addBody([
      kExprLocalGet, 0,
      kExprLocalGet, 1,
      kExprLocalGet, 2,
      ...GCInstr(kExprArraySet), builder.$methodsTypeIndex,
    ])
    .exportFunc();

  builder
    .addFunction("makeDataArray", makeSig([kWasmI32], [refData]))
    .addBody([
      kExprLocalGet, 0,
      ...GCInstr(kExprArrayNewDefault), builder.$dataTypeIndex,
    ])
    .exportFunc();

  builder
    .addFunction("setData", makeSig([refData, kWasmI32, kWasmI32], []))
    .addBody([
      kExprLocalGet, 0,
      kExprLocalGet, 1,
      kExprLocalGet, 2,
      ...GCInstr(kExprArraySet), builder.$dataTypeIndex
    ])
    .exportFunc();

  builder.addExport("configureAll", builder.$configureAllFuncIndex);

  builder
    .addFunction("makeStructWithProto", makeSig([kWasmExternRef], [refStruct]))
    .addBody([
      kExprLocalGet, 0,
      ...GCInstr(kExprStructNew), descTypeIndex,
      ...GCInstr(kExprStructNewDefaultDesc), structTypeIndex,
    ])
    .exportFunc();

  builder
    .addFunction("getStructCount", makeSig([refStruct], [kWasmI32]))
    .addBody([
      kExprLocalGet, 0,
      ...GCInstr(kExprStructGet), structTypeIndex, 0,
    ])
    .exportFunc();

  builder
    .addFunction("setStructCount", makeSig([refStruct, kWasmI32], []))
    .addBody([
      kExprLocalGet, 0,
      kExprLocalGet, 1,
      ...GCInstr(kExprStructSet), structTypeIndex, 0,
    ])
    .exportFunc();

  const instance = builder.instantiate({}, { builtins: ["js-prototypes"] });

  makeProtosArray = (protos) => {
    const array = instance.exports.makeProtosArray(protos.length);
    for (let i = 0; i < protos.length; i++) {
      instance.exports.setProto(array, i, protos[i]);
    }
    return array;
  };

  makeMethodsArray = (methods) => {
    const array = instance.exports.makeMethodsArray(methods.length);
    for (let i = 0; i < methods.length; i++) {
      instance.exports.setMethod(array, i, methods[i]);
    }
    return array;
  };

  makeDataArray = (data) => {
    const array = instance.exports.makeDataArray(data.length);
    for (let i = 0; i < data.length; i++) {
      instance.exports.setData(array, i, data[i]);
    }
    return array;
  };

  configureAll = instance.exports.configureAll;
  makeStructWithProto = instance.exports.makeStructWithProto;
  getStructCount = instance.exports.getStructCount;
  setStructCount = instance.exports.setStructCount;
  stringToBytes = builder.stringToBytes;
});

test(() => {
  
  const builder = new WasmModuleBuilder();
  addConfigureAll(builder);
  const buffer = builder.toBuffer();

  assert_true(WebAssembly.validate(buffer, { builtins: ["js-prototypes"] }));

  
  const module = new WebAssembly.Module(buffer, { builtins: ["js-prototypes"] });
  new WebAssembly.Instance(module, { builtins: ["js-prototypes"]});
}, "import builtin");

test(() => {
  
  
  const builder = new WasmModuleBuilder();
  builder.startRecGroup();
  addConfigureAll(builder);
  builder.endRecGroup();

  const buffer = builder.toBuffer();

  assert_false(WebAssembly.validate(buffer, { builtins: ["js-prototypes"] }));

  
  assert_true(WebAssembly.validate(buffer));

  assert_throws_js(WebAssembly.CompileError, () => {
    new WebAssembly.Module(buffer, { builtins: ["js-prototypes"] });
  });
}, "wrong import type");

test(() => {
  
  configureAll(makeProtosArray([]),
               makeMethodsArray([]),
               makeDataArray([0]),
               null);
}, "trivial");

test(() => {
  
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(null, makeMethodsArray([]), makeDataArray([0]), null);
  });
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([]), null, makeDataArray([0]), null);
  });
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([]), makeMethodsArray([]), null, null);
  });
}, "null array references");

test(() => {
  
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([]),
                 makeMethodsArray([]),
                 makeDataArray([]),
                 null);
  });
}, "empty data");

test(() => {
  
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([]),
                 makeDataArray([0]),
                 null);
  });
}, "extra prototypes");

test(() => {
  
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([]),
                 makeMethodsArray([getStructCount]),
                 makeDataArray([0]),
                 null);
  });
}, "extra methods");

test(() => {
  
  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([]),
                 makeMethodsArray([]),
                 makeDataArray([0, 0]),
                 null);
  });
}, "extra data");

test(() => {
  
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    0, 
    3, 
    0x00, 
    ...stringToBytes("count"),
    0x01, 
    ...stringToBytes("x"),
    0x02, 
    ...stringToBytes("x"),
  ];

  const proto = {};
  configureAll(makeProtosArray([proto]),
               makeMethodsArray([getStructCount, getStructCount, setStructCount]),
               makeDataArray(data),
               null);

  const struct = makeStructWithProto(proto);
  assert_equals(Object.getPrototypeOf(struct), proto);

  assert_true(Object.hasOwn(proto, "count"));
  assert_true(Object.hasOwn(proto, "x"));

  const countProp = Object.getOwnPropertyDescriptor(proto, "count");
  assert_true(countProp.writable);
  assert_false(countProp.enumerable);
  assert_true(countProp.configurable);
  assert_true(Object.hasOwn(countProp, "value"));
  assert_false(Object.hasOwn(countProp, "get"));
  assert_false(Object.hasOwn(countProp, "set"));
  assert_not_equals(countProp.value, getStructCount);

  const xProp = Object.getOwnPropertyDescriptor(proto, "x");
  assert_false(xProp.enumerable);
  assert_true(xProp.configurable);
  assert_false(Object.hasOwn(xProp, "writable"));
  assert_false(Object.hasOwn(xProp, "value"));
  assert_true(Object.hasOwn(xProp, "get"));
  assert_true(Object.hasOwn(xProp, "set"));
  assert_not_equals(xProp.get, getStructCount);
  assert_not_equals(xProp.set, setStructCount);

  assert_equals(struct.count(), 0);
  assert_equals(struct.x, 0);
  assert_equals(struct.x = 42, 42);
  assert_equals(struct.x, 42);
  assert_equals(struct.count(), 42);
}, "configure methods");

test(() => {
  
  for (let methodKind of [0x00, 0x01, 0x02]) {
    const data = [
      1, 
      ...wasmSignedLeb(-1), 
      0, 
      1, 
      methodKind, 
      ...stringToBytes("count"),
    ];

    const proto = {};
    assert_throws_js(WebAssembly.RuntimeError, () => {
      configureAll(makeProtosArray([proto]),
                  makeMethodsArray([null]),
                  makeDataArray(data),
                  null);
    });
  }
}, "null methods");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    0, 
    1, 
    0x00, 
    ...stringToBytes("x"),
  ];

  let dataArray = makeDataArray(data);
  let methodsArray = makeMethodsArray([getStructCount]);

  const nonextensible = {};
  Object.preventExtensions(nonextensible);

  const unwritable = {};
  Object.defineProperty(unwritable, "x", { writable: false });

  for (let disallowed of [null, undefined, nonextensible, unwritable, 10, "foo"]) {
    const protosArray = makeProtosArray([disallowed]);
    assert_throws_js(TypeError, () => {
      configureAll(protosArray, methodsArray, dataArray, null);
    });
  }

  const rewritable = { x: 5 };
  Object.preventExtensions(rewritable);

  const otherUnwritable = {};
  Object.defineProperty(otherUnwritable, "y", { writable: false });

  for (let allowed of [rewritable, otherUnwritable]) {
    const protosArray = makeProtosArray([allowed]);
    configureAll(protosArray, methodsArray, dataArray, null);
    assert_true(Object.hasOwn(allowed, "x"));
    assert_equals(makeStructWithProto(allowed).x(), 0);
  }
}, "rewrite properties");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    1, 
    ...stringToBytes("MyStruct"),
    3, 
    0x00, 
    ...stringToBytes("method"),
    0x01, 
    ...stringToBytes("x"),
    0x02, 
    ...stringToBytes("x"),
    0, 
  ];

  const proto = {};
  const constructors = {};
  var count = 0;
  const method = asWasmFunction((x) => { return count + x; }, kSig_i_i);
  const getter = asWasmFunction(() => { return count; }, kSig_i_v);
  const setter = asWasmFunction((x) => { count = x; }, kSig_v_i);
  configureAll(makeProtosArray([proto]),
               makeMethodsArray([
                 makeStructWithProto,
                 method,
                 getter,
                 setter,
               ]),
               makeDataArray(data),
               constructors);

  assert_true(Object.hasOwn(proto, "constructor"));
  assert_true(Object.hasOwn(constructors, "MyStruct"));

  const constructorProp = Object.getOwnPropertyDescriptor(proto, "constructor");
  assert_true(constructorProp.configurable);
  assert_false(constructorProp.enumerable);
  assert_true(constructorProp.writable);
  assert_true(Object.hasOwn(constructorProp, "value"));
  assert_false(Object.hasOwn(constructorProp, "get"));
  assert_false(Object.hasOwn(constructorProp, "set"));

  const myStructProp = Object.getOwnPropertyDescriptor(constructors, "MyStruct");
  assert_true(myStructProp.configurable);
  assert_true(myStructProp.enumerable);
  assert_true(myStructProp.writable);
  assert_true(Object.hasOwn(myStructProp, "value"));
  assert_false(Object.hasOwn(myStructProp, "get"));
  assert_false(Object.hasOwn(myStructProp, "set"));

  const MyStruct = constructors.MyStruct;
  assert_equals(proto.constructor, MyStruct);
  assert_not_equals(MyStruct, makeStructWithProto);

  assert_true(Object.hasOwn(MyStruct, "prototype"));
  assert_true(Object.hasOwn(MyStruct, "method"));
  assert_true(Object.hasOwn(MyStruct, "name"));
  assert_true(Object.hasOwn(MyStruct, "x"));

  const prototypeProp = Object.getOwnPropertyDescriptor(MyStruct, "prototype");
  assert_false(prototypeProp.configurable);
  assert_false(prototypeProp.enumerable);
  assert_false(prototypeProp.writable);
  assert_true(Object.hasOwn(prototypeProp, "value"));
  assert_false(Object.hasOwn(prototypeProp, "get"));
  assert_false(Object.hasOwn(prototypeProp, "set"));
  assert_equals(MyStruct.prototype, proto);

  const methodProp = Object.getOwnPropertyDescriptor(MyStruct, "method");
  assert_true(methodProp.configurable);
  assert_false(methodProp.enumerable);
  assert_true(methodProp.writable);
  assert_true(Object.hasOwn(methodProp, "value"));
  assert_false(Object.hasOwn(methodProp, "get"));
  assert_false(Object.hasOwn(methodProp, "set"));
  assert_equals(MyStruct.method, method);

  const nameProp = Object.getOwnPropertyDescriptor(MyStruct, "name");
  assert_true(nameProp.configurable);
  assert_false(nameProp.enumerable);
  assert_false(nameProp.writable);
  assert_true(Object.hasOwn(nameProp, "value"));
  assert_false(Object.hasOwn(nameProp, "get"));
  assert_false(Object.hasOwn(nameProp, "set"));
  assert_equals(MyStruct.name, "MyStruct");

  const xProp = Object.getOwnPropertyDescriptor(MyStruct, "x");
  assert_true(xProp.configurable);
  assert_false(xProp.enumerable);
  assert_false(Object.hasOwn(xProp, "writable"));
  assert_false(Object.hasOwn(xProp, "value"));
  assert_true(Object.hasOwn(xProp, "get"));
  assert_true(Object.hasOwn(xProp, "set"));
  assert_equals(xProp.get, getter);
  assert_equals(xProp.set, setter);

  assert_true(makeStructWithProto(proto) instanceof MyStruct);
  assert_true(MyStruct(proto) instanceof MyStruct);
  assert_true(new MyStruct(proto) instanceof MyStruct);

  assert_equals(MyStruct.method(42), 42);
  assert_equals(MyStruct.x, 0);
  assert_equals(count, 0);
  assert_equals(MyStruct.x = 42, 42);
  assert_equals(MyStruct.x, 42);
  assert_equals(count, 42);
  assert_equals(MyStruct.method(42), 84);
}, "configure static methods");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    1, 
    ...stringToBytes("Foo"),
    0, 
    0, 
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([]),
                 makeDataArray(data),
                 {});
  });
}, "no available constructor");

test(() => {
  
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    1, 
    ...stringToBytes("Foo"),
    0, 
    0, 
  ];

  const nonextensible = {};
  Object.preventExtensions(nonextensible);

  const unwritable = {};
  Object.defineProperty(unwritable, "Foo", { writable: false });

  for (disallowed of [null, undefined, 10, "foo", nonextensible, unwritable]) {
    assert_throws_js(TypeError, () => {
      configureAll(makeProtosArray([{}]),
                   makeMethodsArray([makeStructWithProto]),
                   makeDataArray(data),
                   disallowed);
    });
  }
}, "unwritable constructors object");

test(() => {
  
  for (let methodKind of [0x00, 0x01, 0x02]) {
    const data = [
      1, 
      ...wasmSignedLeb(-1), 
      1, 
      ...stringToBytes("Foo"),
      1, 
      methodKind, 
      ...stringToBytes("method"),
      0, 
    ];

    const proto = {};
    const constructors = {};
    assert_throws_js(WebAssembly.RuntimeError, () => {
      configureAll(makeProtosArray([proto]),
                  makeMethodsArray([makeStructWithProto, null, null, null]),
                  makeDataArray(data),
                  constructors);
    });
  }
}, "null static methods");

test(() => {
  
  const data = [
    2, 
    ...wasmSignedLeb(-1), 
    0, 
    0, 
    0, 
    0, 
    0, 
  ];

  for (let allowed of [null, {}, Object.getPrototypeOf({}), new Proxy({}, {})]) {
    let proto = {};
    configureAll(makeProtosArray([allowed, proto]),
                 makeMethodsArray([]),
                 makeDataArray(data),
                 null);
    assert_equals(Object.getPrototypeOf(proto), allowed);
  }

  for (let disallowed of [undefined, 10, "foo"]) {
    let proto = {};
    assert_throws_js(TypeError, () => {
      configureAll(makeProtosArray([disallowed, proto]),
                   makeMethodsArray([]),
                   makeDataArray(data),
                   null);
    });
  }
}, "configure parent prototypes");

test(() => {
  
  const data = [
    4, 
    ...wasmSignedLeb(-1), 
    0, 0, 
    0, 
    0, 0, 
    1, 
    0, 0, 
    2, 
    0, 0, 
  ];

  const a = {};
  const b = {};
  const c = {};
  const d = {};

  configureAll(makeProtosArray([d, c, b, a]),
               makeMethodsArray([]),
               makeDataArray(data),
               null);

  assert_equals(Object.getPrototypeOf(a), b);
  assert_equals(Object.getPrototypeOf(b), c);
  assert_equals(Object.getPrototypeOf(c), d);
  assert_equals(Object.getPrototypeOf(d), Object.getPrototypeOf({}));
}, "prototype chain");

test(() => {
  
  const data = [
    2, 
    ...wasmSignedLeb(-1), 
    1, ...stringToBytes("Base"), 0, 
    1, 0x00, ...stringToBytes("getCount"), 
    0, 
    1, ...stringToBytes("Sub"), 0, 
    1, 0x00, ...stringToBytes("setCount"), 
  ];

  const baseProto = {};
  const subProto = {};
  const constructors = {};

  configureAll(
    makeProtosArray([baseProto, subProto]),
    makeMethodsArray([
      makeStructWithProto,
      getStructCount,
      makeStructWithProto,
      setStructCount,
    ]),
    makeDataArray(data),
    constructors,
  );

  assert_equals(Object.getPrototypeOf(subProto), baseProto);
  const sub = new constructors.Sub(subProto);
  assert_true(sub instanceof constructors.Sub);
  assert_true(sub instanceof constructors.Base);
  assert_equals(sub.getCount(), 0);
  sub.setCount(7);
  assert_equals(sub.getCount(), 7);

  const childProto = {};
  const failData = [
    2, 
    ...wasmSignedLeb(-1), 
    0, 0, 
    0, 
    1, ...stringToBytes("Sub"), 0, 
    0, 
  ];

  
  
  
  
  assert_throws_js(TypeError, () => {
    configureAll(
      makeProtosArray([baseProto, childProto]),
      makeMethodsArray([makeStructWithProto]),
      makeDataArray(failData),
      null,
    );
  });
  assert_equals(Object.getPrototypeOf(childProto), baseProto);
}, "parent prototype with constructors and methods");

test(() => {
  
  const data = [
    1, 
    0, 
    0, 0, 
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([]),
                 makeDataArray(data),
                 null);
  });
}, "prototype self reference");

test(() => {
  
  const data = [
    2, 
    1, 
    0, 0, 
    ...wasmSignedLeb(-1), 
    0, 0, 
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}, {}]),
                 makeMethodsArray([]),
                 makeDataArray(data),
                 null);
  });
}, "prototype forward reference");

test(() => {
  
  for (const data of [
    [
      1, 
      
    ],
    [
      1, 
      ...wasmSignedLeb(-1), 
      0, 
      
    ],
  ]) {
    assert_throws_js(WebAssembly.RuntimeError, () => {
      configureAll(makeProtosArray([{}]),
                   makeMethodsArray([]),
                   makeDataArray(data),
                   null);
    });
  }
}, "early end of data");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    0, 
    1, 
    0x03, 
    ...stringToBytes("invalid"),
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([getStructCount]),
                 makeDataArray(data),
                 null);
  });
}, "invalid property kind");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    2, 
    0, 
    0, 
    0, 
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([makeStructWithProto, makeStructWithProto]),
                 makeDataArray(data),
                 null);
  });
}, "multiple constructors");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    1, 
    0x4, 
    0xF0, 0x9F, 0x8E, 0xB6, 
    0, 
    1, 
    0x00, 
    0x3, 
    0xea, 0x99, 0xae, 
  ];

  const proto = {};
  const constructors = {};
  configureAll(makeProtosArray([proto]),
               makeMethodsArray([makeStructWithProto, getStructCount]),
               makeDataArray(data),
               constructors);
  assert_true(Object.hasOwn(constructors, "\u{1F3B6}"));
  assert_true(Object.hasOwn(proto, "\u{A66E}"));
}, "UTF-8 names");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    0, 
    1, 
    0x00, 
    0x2, 
    0b11011111, 0b00000000, 
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([getStructCount]),
                 makeDataArray(data),
                 null);
  });
}, "invalid method name");

test(() => {
  
  const data = [
    1, 
    ...wasmSignedLeb(-1), 
    1, 
    0x3, 
    0b11100000, 0b10000000, 0b00000000, 
    0, 
    0, 
  ];

  assert_throws_js(WebAssembly.RuntimeError, () => {
    configureAll(makeProtosArray([{}]),
                 makeMethodsArray([makeStructWithProto]),
                 makeDataArray(data),
                 {});
  });
}, "invalid constructor name");
