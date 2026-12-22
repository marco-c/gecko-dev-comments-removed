









var date = new Date(Date.UTC(1970, 0, 100000001, 0, 0, 0, 0));

assert.sameValue(date.toISOString(), "+275760-09-13T00:00:00.000Z");

reportCompare(0, 0);
