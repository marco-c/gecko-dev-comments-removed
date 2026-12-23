


"use strict";







Services.scriptloader.loadSubScript(
  "chrome://mochitests/content/browser/widget/tests/browser/file_gtk_im_context_emulator_base.js",
  this
);



let didResetIME = false;
SimpleTest.registerTaskCleanupFunction(() => {
  didResetIME = false;
});

const emulator = new (class extends GtkIMContextEmulatorBase {
  onReset() {
    didResetIME = true;
  }
})();
emulator.attachForTestTo(window);



add_task(async function test_bug1176959() {
  await BrowserTestUtils.withNewTab(
    "data:text/html,<!doctype html><input value=xyz>",
    async browser => {
      await SpecialPowers.spawn(browser, [], async () => {
        const input = content.document.querySelector("input");
        input.focus();
        input.selectionStart = input.selectionEnd = 3;
        content.inputEventPromise = new Promise(resolve => {
          input.addEventListener("input", e => {
            if (e.data === "a") {
              resolve();
            }
          });
        });
        
        await new Promise(r => content.requestAnimationFrame(r));
        await new Promise(r => content.requestAnimationFrame(r));
      });
      didResetIME = false;
      emulator.sendDeleteSurroundingSignal(-1, 1);
      emulator.sendPreeditStartSignal();
      emulator.sendPreeditChangedSignal("z", 0);
      emulator.sendPreeditChangedSignal("a", 0);
      const value = await SpecialPowers.spawn(browser, [], async () => {
        await content.inputEventPromise;
        
        await new Promise(r => content.requestAnimationFrame(r));
        await new Promise(r => content.requestAnimationFrame(r));
        return content.document.querySelector("input").value;
      });
      is(value, "xya", "Final value should be correct.");
      is(didResetIME, false, "Undo-commit shouldn't reset IME");
      emulator.sendPreeditEndSignal();
    }
  );
});
