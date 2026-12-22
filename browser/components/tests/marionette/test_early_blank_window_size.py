



import json
import os

from marionette_harness import MarionetteTestCase

BROWSER_DOC = "chrome://browser/content/browser.xhtml"
PERSISTED_SIZE = [900, 700]


class TestEarlyBlankWindowSize(MarionetteTestCase):
    def tearDown(self):
        self.marionette.quit(in_app=False, clean=True)
        super().tearDown()

    def test_persisted_size_is_restored(self):
        profile_path = self.marionette.profile_path
        self.marionette.quit()

        
        
        width, height = PERSISTED_SIZE
        window = {"width": str(width), "height": str(height), "sizemode": "normal"}
        with open(os.path.join(profile_path, "xulstore.json"), "w") as f:
            json.dump({BROWSER_DOC: {"main-window": window}}, f)

        self.marionette.start_session()

        
        
        with self.marionette.using_context("chrome"):
            size = self.marionette.execute_script(
                """
                const appWin = window.docShell.treeOwner
                  .QueryInterface(Ci.nsIInterfaceRequestor)
                  .getInterface(Ci.nsIAppWindow);
                return [
                  window.innerWidth + appWin.outerToInnerWidthDifferenceInCSSPixels,
                  window.innerHeight + appWin.outerToInnerHeightDifferenceInCSSPixels,
                ];
                """
            )
        self.assertEqual(size, PERSISTED_SIZE)
