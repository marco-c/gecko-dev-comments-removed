






class GfxUtils {
  #window;
  #isRecording = false;
  #isCapturingFrames = false;

  


  constructor(window) {
    this.#window = window;
  }

  init() {
    if (Services.prefs.getBoolPref("gfx.webrender.debug.enable-capture")) {
      this.registerCaptureShortcuts();
    }
  }

  






  registerCaptureShortcuts() {
    let { document } = this.#window;
    
    
    let keyset = document.createXULElement("keyset");
    keyset.id = "gfxDebugKeyset";

    for (let [command, macKey, key] of [
      ["wrCaptureCmd", "3", "#"],
      ["wrToggleCaptureSequenceCmd", "6", "^"],
    ]) {
      let keyElement = document.createXULElement("key");
      keyElement.id = `key_${command}`;
      keyElement.setAttribute("command", command);
      if (AppConstants.platform == "macosx") {
        keyElement.setAttribute("key", macKey);
        keyElement.setAttribute("modifiers", "control,shift");
      } else {
        keyElement.setAttribute("key", key);
        keyElement.setAttribute("modifiers", "control");
      }
      keyset.appendChild(keyElement);
    }

    document.documentElement.appendChild(keyset);
  }

  


  toggleWindowRecording() {
    this.#window.windowUtils.setCompositionRecording(!this.#isRecording);
    this.#isRecording = !this.#isRecording;
  }
  


  webrenderCapture() {
    this.#window.windowUtils.wrCapture();
  }

  captureSequencePath = "wr-capture-sequence";
  captureSequenceFlags =
    Ci.nsIDOMWindowUtils.WR_CAPTURE_SCENE |
    Ci.nsIDOMWindowUtils.WR_CAPTURE_EXTERNAL_RESOURCES;

  



  toggleWebrenderCaptureSequence() {
    this.#isCapturingFrames = !this.#isCapturingFrames;
    if (this.#isCapturingFrames) {
      this.#window.windowUtils.wrStartCaptureSequence(
        this.captureSequencePath,
        this.captureSequenceFlags
      );
    } else {
      this.#window.windowUtils.wrStopCaptureSequence();
    }
  }
}

var gGfxUtils = new GfxUtils(window);
