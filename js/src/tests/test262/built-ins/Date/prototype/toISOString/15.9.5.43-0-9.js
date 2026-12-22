









var date = new Date(Date.UTC(1970, 0, -99999999, 0, 0, 0, 0));

assert.sameValue(date.toISOString(), "-271821-04-20T00:00:00.000Z");

reportCompare(0, 0);
