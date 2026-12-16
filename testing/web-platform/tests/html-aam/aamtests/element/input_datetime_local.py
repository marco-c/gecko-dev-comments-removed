

TEST_HTML = "<input id='target' type='datetime-local'>"

def test_atspi(atspi, session, inline):
    session.url = inline(TEST_HTML)

    
    

    node = atspi.find_node("target", session.url)
    assert atspi.Accessible.get_role(node) == atspi.Role.DATE_EDITOR




















