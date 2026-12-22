


load(libdir + "asserts.js");

class Base {}


class Outer extends Base {
  #outerMethod() { return 1; }
  constructor() {
    class Inner {
      [(super(),
        assertThrowsInstanceOf(() => this.#innerMethod, TypeError),
        "key")]() {}
      #innerMethod() {}
      static hasInner(o) { return #innerMethod in o; }
    }
    assertEq(this.#outerMethod(), 1);
    assertEq(Inner.hasInner(this), false);
    assertEq(Inner.hasInner(new Inner()), true);
  }
  static hasOuter(o) { return #outerMethod in o; }
}
for (let i = 0; i < 20; i++) {
  assertEq(Outer.hasOuter(new Outer()), true);
}



class OuterArrow extends Base {
  #outerMethod() { return 1; }
  constructor(f = () => {
    class Inner {
      #innerMethod() {}
      [super()]() {}
      static hasInner(o) { return #innerMethod in o; }
    }
    return Inner;
  }) {
    let Inner = f();
    assertEq(this.#outerMethod(), 1);
    assertEq(Inner.hasInner(this), false);
  }
  static hasOuter(o) { return #outerMethod in o; }
}
for (let i = 0; i < 20; i++) {
  assertEq(OuterArrow.hasOuter(new OuterArrow()), true);
}


class OuterNoBrand extends Base {
  constructor() {
    class Inner {
      #innerMethod() {}
      [super()]() {}
      static hasInner(o) { return #innerMethod in o; }
    }
    assertEq(Inner.hasInner(this), false);
  }
}
for (let i = 0; i < 20; i++) {
  new OuterNoBrand();
}



class OuterParam extends Base {
  #outerMethod() { return 1; }
  constructor(Inner = class {
    #innerMethod() {}
    [super()]() {}
    static hasInner(o) { return #innerMethod in o; }
  }) {
    assertEq(this.#outerMethod(), 1);
    assertEq(Inner.hasInner(this), false);
  }
  static hasOuter(o) { return #outerMethod in o; }
}
for (let i = 0; i < 20; i++) {
  assertEq(OuterParam.hasOuter(new OuterParam()), true);
}





function makeOuter(superCall, forceFullParse) {
  return evaluate(`
    (class Outer extends Base {
      #outerMethod() { return 1; }
      constructor() {
        class Inner {
          [(${superCall},
            assertThrowsInstanceOf(() => this.#innerMethod, TypeError),
            "key")]() {}
          #innerMethod() {}
          static hasInner(o) { return #innerMethod in o; }
        }
        assertEq(this.#outerMethod(), 1);
        assertEq(Inner.hasInner(this), false);
        assertEq(Inner.hasInner(new Inner()), true);
      }
      static hasOuter(o) { return #outerMethod in o; }
    })
  `, {forceFullParse});
}

const superCalls = [
  "super()",
  "(() => super())()",
  "eval('super()')",
  "eval('(() => super())()')",
  "(() => eval('super()'))()",
  "(() => eval('(() => super())()'))()",
  "(class { #q() {} [super()]() {} })",
  "(class { #q() {} [(() => super())()]() {} })",
  "eval('(class { #q() {} [super()]() {} })')",
  "(class extends (super(), Base) { #q() {} })",
  "(class { #q() {} [class { #r() {} [super()]() {} }]() {} })",
  "(async () => super())()",
  "(() => { let x = 1; (() => x)(); { let y = 2; (() => y)(); super(); } })()",
];
for (let superCall of superCalls) {
  for (let forceFullParse of [false, true]) {
    let Outer = makeOuter(superCall, forceFullParse);
    for (let i = 0; i < 20; i++) {
      assertEq(Outer.hasOuter(new Outer()), true);
    }
  }
}



var returnObject;
class ReturnBase {
  constructor() {
    return returnObject;
  }
}
class OuterReturn extends ReturnBase {
  #outerMethod() {}
  constructor() {
    class Inner {
      #innerMethod() {}
      [super()]() {}
    }
  }
}
returnObject = {};
new OuterReturn();
assertThrowsInstanceOf(() => new OuterReturn(), TypeError);


class OuterBlocks extends Base {
  #outerMethod() { return 1; }
  constructor() {
    let a = 1;
    (() => a)();
    {
      let b = 2;
      (() => b)();
      class Inner {
        #innerMethod() {}
        [(() => { let c = 3; (() => c)(); { let d = 4; (() => d)(); super(); } })()]() {}
        static hasInner(o) { return #innerMethod in o; }
      }
      assertEq(Inner.hasInner(this), false);
    }
    assertEq(this.#outerMethod(), 1);
  }
  static hasOuter(o) { return #outerMethod in o; }
}
for (let i = 0; i < 20; i++) {
  assertEq(OuterBlocks.hasOuter(new OuterBlocks()), true);
}
