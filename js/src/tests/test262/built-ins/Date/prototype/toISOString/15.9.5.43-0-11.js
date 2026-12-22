









var date = new Date(Date.UTC(1970, 0, 100000001, 0, 0, 0, -1));

assert.sameValue(date.toISOString(), "+275760-09-12T23:59:59.999Z");

reportCompare(0, 0);
