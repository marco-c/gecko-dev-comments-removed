












'use strict';

eventsTest('large values mixed with small values, read requests only', [
  ['get', 2],
  ['getall', 4],
  ['get-empty', 5],
  ['get', 4],
  ['getall', 4],
  ['get-empty', 6],
  ['get', 2],
  ['get', 1],
  ['get', 4],
  ['getall', 4],
  ['get', 2],
  ['get', 3],
  ['get-empty', 5],
], 'readonly');
