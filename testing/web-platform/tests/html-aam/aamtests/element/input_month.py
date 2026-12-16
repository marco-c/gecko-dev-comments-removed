

TEST_HTML = "<input id='target' type='month'>"

def test_atspi(atspi, session, inline):
    session.url = inline(TEST_HTML)

    
    
    
    
    
    
    

    node = atspi.find_node("target", session.url)
    if atspi.Accessible.get_role(node) == atspi.Role.ENTRY:
        assert "STATE_SINGLE_LINE" in atspi.get_state_list_helper(node)
        assert "text-input-type:month" in atspi.Accessible.get_attributes_as_array(node)
    else:
        assert atspi.Accessible.get_role(node) == atspi.Role.DATE_EDITOR




















