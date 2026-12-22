



from marionette_harness import MarionetteTestCase


class TestSkeletonUI(MarionetteTestCase):
    def check_skeleton_ui_shown(self, expected):
        with self.marionette.using_context(self.marionette.CONTEXT_CHROME):
            showed = self.marionette.execute_script(
                "return Services.startup.showedPreXULSkeletonUI;"
            )
            self.assertEqual(
                showed,
                expected,
                f"Expected showedPreXULSkeletonUI to be {expected}, got {showed}",
            )

    def restart_with_args(self, extra_args=None):
        
        
        
        
        self.marionette.quit()
        self.marionette.instance.app_args = self.orig_args + (extra_args or [])
        self.marionette.start_session()

    def setUp(self):
        super().setUp()
        self.orig_args = list(self.marionette.instance.app_args)

    def tearDown(self):
        self.marionette.instance.app_args = self.orig_args
        super().tearDown()

    def test_skeleton_ui(self):
        
        
        
        
        rect = self.marionette.window_rect
        self.marionette.set_window_rect(width=rect["width"] + 1, height=rect["height"])

        try:
            self.restart_with_args()
            self.check_skeleton_ui_shown(True)

            self.restart_with_args(["--test-skeleton-not-shown"])
            self.check_skeleton_ui_shown(False)
        finally:
            self.marionette.set_window_rect(width=rect["width"], height=rect["height"])
            self.restart_with_args()
