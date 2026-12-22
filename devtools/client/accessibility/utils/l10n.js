



"use strict";

let localization;
function getLocalization() {
  if (!localization) {
    localization = new Localization(
      ["devtools/client/accessibility.ftl"],
      true
    );
  }
  return localization;
}

exports.L10N = {
  








  getStr(id, args) {
    return getLocalization().formatValueSync(id, args);
  },

  








  getMessage(id) {
    const [message] = getLocalization().formatMessagesSync([{ id }]);
    const attributes = {};
    for (const { name, value } of message?.attributes || []) {
      attributes[name] = value;
    }
    return { value: message?.value ?? null, attributes };
  },

  







  getAttributes(id) {
    return this.getMessage(id).attributes;
  },
};
