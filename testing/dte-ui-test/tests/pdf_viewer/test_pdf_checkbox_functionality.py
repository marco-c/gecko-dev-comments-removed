import pytest
from auto_fxui.page_object import GenericPdf

PDF_FILE_NAME = "pdf_form_controls.pdf"


@pytest.fixture()
def test_case():
    return "1017491"


@pytest.fixture()
def file_name():
    return PDF_FILE_NAME


def test_pdf_checkboxes_work_correctly(pdf_viewer: GenericPdf):
    """
    C1017491: Verify that the checkboxes work correctly
    """
    
    pdf_viewer.element_visible("first-checkbox")

    
    checkbox = pdf_viewer.select_and_return_checkbox("first-checkbox")
    pdf_viewer.element_selected("first-checkbox")

    
    pdf_viewer.click_on("pdf-body")
    pdf_viewer.expect(lambda _: checkbox.is_selected())
