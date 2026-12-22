



const SILENCE_DURATION_SEC = 0.05;

class SilenceDetector extends AudioWorkletProcessor {
  constructor() {
    super();
    
    this.isSilent = true;
    this.hasInput = false;
    this.silentFrames = 0;
  }

  detectSilence(hasInput, input) {
    
    if (!hasInput) {
      this.silentFrames = 0;
      return true;
    }

    
    const channel = input[0];
    if (channel.some((sample) => sample !== 0)) {
      this.silentFrames = 0;
      return false;
    }

    
    if (this.isSilent) {
      return true;
    }

    
    this.silentFrames += channel.length;
    return this.silentFrames >= sampleRate * SILENCE_DURATION_SEC;
  }

  process(inputs, outputs, parameters) {
    const input = inputs[0];
    const currentHasInput = input && input.length > 0;
    const isCurrentlySilent = this.detectSilence(currentHasInput, input);

    
    const hasInputChanged = this.hasInput !== currentHasInput;
    const isSilentChanged = this.isSilent !== isCurrentlySilent;

    
    this.hasInput = currentHasInput;
    this.isSilent = isCurrentlySilent;

    
    if (hasInputChanged || isSilentChanged) {
      this.port.postMessage({
        type: "stateChanged",
        isSilent: this.isSilent,
        hasInput: this.hasInput,
        hasInputChanged: hasInputChanged,
        isSilentChanged: isSilentChanged,
      });
    }

    
    
    return true;
  }
}

registerProcessor("silence-detector", SilenceDetector);
