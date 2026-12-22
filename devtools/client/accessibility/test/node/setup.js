



"use strict";




const Enzyme = require("enzyme");
const Adapter = require("enzyme-adapter-react-16");
Enzyme.configure({ adapter: new Adapter() });

const {
  setMocksInGlobal,
} = require("resource://devtools/client/shared/test-helpers/shared-node-helpers.js");
setMocksInGlobal();

const {
  createLocalizationMock,
} = require("resource://devtools/client/shared/test-helpers/jest-fixtures/Localization.js");
global.Localization = createLocalizationMock(require("@fluent/bundle"));
