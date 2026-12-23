import pytest
from auto_fxui.browser_object import AutofillPopup
from auto_fxui.page_object import AboutPrefs, CreditCardFill
from selenium.webdriver import Firefox


@pytest.fixture()
def test_case():
    return "122388"


@pytest.fixture()
def prefs_category():
    return "passwordsAutofill"


def test_enable_disable_form_autofill_cc(
    driver: Firefox,
    about_prefs: AboutPrefs,
    autofill_popup: AutofillPopup,
    credit_card_autofill: CreditCardFill,
):
    """
    C122388, tests that after saving cc information and toggling the autofill credit
    cards box the dropdown does not appear.

    Arguments:
        about_prefs: AboutPrefs instance
        autofill_popup: AutofillPopup instance
        credit_card_autofill: CreditCardFill instance
    """

    
    credit_card_autofill.open()

    
    credit_card_autofill.scroll_to_form_field()

    
    credit_card_autofill.fill_and_save()

    
    about_prefs.open()

    
    about_prefs.js_click_on("save-and-fill-payment-methods")

    
    credit_card_autofill.open()

    
    credit_card_autofill.scroll_to_form_field()

    credit_card_autofill.double_click("form-field", labels=["cc-name"])

    
    autofill_popup.ensure_autofill_dropdown_not_visible()
