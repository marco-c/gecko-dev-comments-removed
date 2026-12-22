




import os
import sys

from marionette_driver import Wait


sys.path.append(os.path.dirname(__file__))
from session_store_test_case import SessionStoreTestCase


def inline(title):
    return f"data:text/html;charset=utf-8,<html><head><title>{title}</title></head><body></body></html>"


class TestManualRestoreWithTaskbarTabs(SessionStoreTestCase):
    def setUp(self):
        super().setUp(
            startup_page=1,
            include_private=False,
            restore_on_demand=False,
            taskbartabs_enable=True,
            test_windows=set([
                
                (
                    inline("lorem ipsom"),
                    inline("dolor"),
                ),
            ]),
        )

    """
    Close all regular windows except for a taskbar tab window. The
    session should be over at this point. Opening another regular Firefox
    window will open "restore previous session" in the hamburger menu.
    And clicking it will restore the correct session.
    """

    def test_restore_without_closing_taskbartab(self):
        self.wait_for_windows(
            self.all_windows, "Not all requested windows have been opened"
        )

        
        self.setup_taskbartab_restore_scenario()

        
        
        self.assertEqual(
            self.marionette.execute_script(
                """
                let newWindow = BrowserWindowTracker.getTopWindow({ allowTaskbarTabs: false });
                return PanelMultiView.getViewNode(
                    newWindow.document,
                    "appMenu-restoreSession"
                ).hasAttribute("disabled");
            """
            ),
            False,
            "The restore last session button should be visible",
        )

        
        self.marionette.execute_script(
            """
                SessionStore.restoreLastSession();
            """
        )

        
        
        
        Wait(self.marionette).until(
            lambda mn: (
                mn.execute_script(
                    """
                let newWindow = BrowserWindowTracker.getTopWindow({ allowTaskbarTabs: false });
                return newWindow.gBrowser.tabs.length;
                """
                )
                == 2
            )
        )


class TestAutoRestoreWithTaskbarTabs(SessionStoreTestCase):
    def setUp(self):
        super().setUp(
            startup_page=3,
            include_private=False,
            restore_on_demand=False,
            taskbartabs_enable=True,
            test_windows=set([
                
                (
                    inline("lorem ipsom"),
                    inline("dolor"),
                ),
            ]),
        )

    """
    Close all regular windows except for a taskbar tab window. The
    session should be over at this point. Opening another regular Firefox
    window will open automatically restore the correct session
    """

    def test_restore_without_closing_taskbartab(self):
        self.wait_for_windows(
            self.all_windows, "Not all requested windows have been opened"
        )

        self.setup_taskbartab_restore_scenario()

        
        
        
        Wait(self.marionette).until(
            lambda mn: (
                mn.execute_script(
                    """
                let newWindow = BrowserWindowTracker.getTopWindow({ allowTaskbarTabs: false });
                return newWindow.gBrowser.tabs.length;
                """
                )
                == 3
            )
        )


class TestRestoreKeepsUnreopenedSavedGroupsWithTaskbarTabs(SessionStoreTestCase):
    def setUp(self):
        super().setUp(
            startup_page=1,
            include_private=False,
            restore_on_demand=True,
            taskbartabs_enable=True,
            test_windows=set([
                (
                    inline("lorem ipsom"),
                    inline("dolor"),
                ),
            ]),
        )

    """
    A tab group that was open at the end of a deferred session becomes a
    saved group. If the last regular window closes while a taskbar tab
    stays open, the last session no longer contains that group. Restoring
    the last session must not forget the saved group.
    """

    def test_saved_group_kept_when_last_session_does_not_reopen_it(self):
        self.wait_for_windows(
            self.all_windows, "Not all requested windows have been opened"
        )

        self.marionette.execute_async_script(
            """
            let resolve = arguments[0];
            gBrowser.addTabGroup([gBrowser.tabs[1]], { id: "group-not-reopened", label: "not-reopened" });
            let { TabStateFlusher } = ChromeUtils.importESModule("moz-src:///browser/components/sessionstore/TabStateFlusher.sys.mjs");
            TabStateFlusher.flushWindow(gBrowser.documentGlobal).then(resolve);
            """
        )

        self.marionette.quit()
        self.marionette.start_session()
        self.marionette.set_context("chrome")

        self.assertEqual(
            self.marionette.execute_script(
                "return SessionStore.savedGroups.map(g => g.id)"
            ),
            ["group-not-reopened"],
            "The open group from the deferred session is now a saved group",
        )

        self.setup_taskbartab_restore_scenario()
        self.restore_last_session()

        self.assertEqual(
            self.marionette.execute_script(
                "return SessionStore.savedGroups.map(g => g.id)"
            ),
            ["group-not-reopened"],
            "The saved group should not be forgotten because the last session did not reopen it",
        )
