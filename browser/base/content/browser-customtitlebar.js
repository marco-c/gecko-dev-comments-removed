



class CustomTitlebarController {
  #window;

  #systemSupported = null;

  #initialized = false;

  #disallowed = {};

  static #prefName = "browser.tabs.inTitlebar";

  


  constructor(window) {
    this.#window = window;
  }

  init() {
    this.#readPref();
    Services.prefs.addObserver(CustomTitlebarController.#prefName, this);

    this.#initialized = true;
    this.#update();
  }

  allowedBy(condition, allow) {
    if (allow) {
      if (condition in this.#disallowed) {
        delete this.#disallowed[condition];
        this.#update();
      }
    } else if (!(condition in this.#disallowed)) {
      this.#disallowed[condition] = null;
      this.#update();
    }
  }

  get systemSupported() {
    if (this.#systemSupported === null) {
      let isSupported = false;
      switch (AppConstants.MOZ_WIDGET_TOOLKIT) {
        case "windows":
        case "cocoa":
          isSupported = true;
          break;
        case "gtk":
          isSupported = this.#window.matchMedia(
            "(-moz-gtk-csd-available)"
          ).matches;
          break;
      }
      this.#systemSupported = isSupported;
    }
    return this.#systemSupported;
  }

  get enabled() {
    return this.#window.document.documentElement.hasAttribute("customtitlebar");
  }

  observe(subject, topic) {
    if (topic == "nsPref:changed") {
      this.#readPref();
    }
  }

  #readPref() {
    let hiddenTitlebar = Services.appinfo.drawInTitlebar;
    this.allowedBy("pref", hiddenTitlebar);
  }

  #update() {
    if (!this.#initialized) {
      return;
    }

    let { document, TabBarVisibility, ToolbarIconColor } = this.#window;
    let allowed =
      this.systemSupported &&
      !this.#window.fullScreen &&
      !Object.keys(this.#disallowed).length;

    document.documentElement.toggleAttribute("customtitlebar", allowed);

    TabBarVisibility.update(true);
    ToolbarIconColor.inferFromText("customtitlebar", this.#window, allowed);
  }

  uninit() {
    Services.prefs.removeObserver(CustomTitlebarController.#prefName, this);
  }
}

var CustomTitlebar = new CustomTitlebarController(window);
