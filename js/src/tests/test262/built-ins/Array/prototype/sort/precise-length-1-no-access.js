













var lengthReadCount = 0;
var accessCount = 0;
var obj = {
  get length() {
    lengthReadCount += 1;
    return 1;
  },
  get 0() {
    accessCount += 1;
    return 0;
  },
  set 0(value) {
    accessCount += 1;
  }
};

Array.prototype.sort.call(obj);

assert.sameValue(lengthReadCount, 1, 'length must be read');
assert.sameValue(accessCount, 0, 'index 0 must not be read or written');

reportCompare(0, 0);
