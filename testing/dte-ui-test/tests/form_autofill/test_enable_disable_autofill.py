import pytest
from auto_fxui.browser_object import AutofillPopup
from auto_fxui.page_object import AboutPrefs, AddressFill
from selenium.webdriver import Firefox


@pytest.fixture()
def prefs_category():
    return "passwordsAutofill"


@pytest.fixture()
def test_case():
    return "122347"


def test_enable_disable_autofill(
    driver: Firefox,
    about_prefs: AboutPrefs,
    address_autofill: AddressFill,
    autofill_popup: AutofillPopup,
):
    """
    C122347, tests that after filling autofill and disabling it in settings that
    the autofill popups do not appear.

    Arguments:
        about_prefs: AboutPrefs instance (passwordsAutofill category)
        address_autofill: AddressFill instance
        autofill_popup: AutofillPopup instance
    """
    address_autofill.open()

    
    address_autofill.scroll_to_form_field()

    
    address_autofill.fill_and_save()

    about_prefs.open()
    
    about_prefs.js_click_on("save-and-fill-addresses")

    address_autofill.open()

    
    address_autofill.scroll_to_form_field()

    
    address_autofill.double_click("form-field", labels=["name"])
    autofill_popup.ensure_autofill_dropdown_not_visible()
