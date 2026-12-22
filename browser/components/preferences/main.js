





















function importIntoWindow(uri) {
  if (window.closed) {
    return {};
  }
  return ChromeUtils.importESModule(uri, { global: "current" });
}

ChromeUtils.defineESModuleGetters(this, {
  BackgroundUpdate: "resource://gre/modules/BackgroundUpdate.sys.mjs",
  UpdateListener: "resource://gre/modules/UpdateListener.sys.mjs",
  TranslationsParent: "resource://gre/actors/TranslationsParent.sys.mjs",
});

importIntoWindow(
  "chrome://browser/content/preferences/config/accessibility.mjs"
);
importIntoWindow(
  "chrome://browser/content/preferences/config/about-firefox.mjs"
);
importIntoWindow("chrome://browser/content/preferences/config/appearance.mjs");
importIntoWindow("chrome://browser/content/preferences/config/languages.mjs");
importIntoWindow(
  "chrome://browser/content/preferences/config/tabs-browsing.mjs"
);





function canShowAiFeature(featureSetting, defaultSetting) {
  return (
    featureSetting.value != "blocked" &&
    !(featureSetting.value == "default" && defaultSetting.value == "blocked")
  );
}

Preferences.addAll([
  
  { id: "browser.privatebrowsing.autostart", type: "bool" },
]);

Preferences.addSetting({
  id: "privateBrowsingAutoStart",
  pref: "browser.privatebrowsing.autostart",
});




function initSettingGroup(id) {
  
  let groups = document.querySelectorAll(`setting-group[groupid=${id}]`);
  let config;
  try {
    config = SettingGroupManager.get(id);
  } catch (e) {
    
    
    config = null;
  }
  for (let group of groups) {
    if (group && config) {
      if (config.inProgress && !srdSectionEnabled(id)) {
        group.remove();
      }
      group.config = config;
      group.getSetting = Preferences.getSetting.bind(Preferences);
      group.srdEnabled = srdSectionPrefs.all;
    }
  }
}
