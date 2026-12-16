"""
C3310314 - Enabled features remain after unblock
Verify that Enabled features remain Enabled after unblocking All AI features from the Kill Switch
"""

import pytest
from auto_fxui.page_object_prefs import AboutPrefs


@pytest.fixture()
def test_case():
    return "3310314"


def test_enabled_features_remain_after_unblock(about_prefs: AboutPrefs):
    """
    C3310314 - Enabled features remain after unblock
    """
    about_prefs.navigate_to_ai_controls()

    
    about_prefs.set_ai_translations("available")

    
    
    about_prefs.toggle_ai_killswitch_click()
    about_prefs.expect_ai_killswitch_state(pressed=True)
    about_prefs.toggle_ai_killswitch_click()
    about_prefs.expect_ai_killswitch_state(pressed=False)

    
    about_prefs.expect(lambda _: about_prefs.get_ai_translations_state() == "available")
