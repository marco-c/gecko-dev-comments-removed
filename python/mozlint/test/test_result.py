



import mozunit
import pytest

from mozlint.result import Issue, ResultSummary


def test_issue_defaults():
    ResultSummary.root = "/fake/root"

    issue = Issue(linter="linter", path="path", message="message", lineno=None)
    assert issue.lineno == 0
    assert issue.column is None
    assert issue.level == "error"

    issue = Issue(
        linter="linter", path="path", message="message", lineno="1", column="2"
    )
    assert issue.lineno == 1
    assert issue.column == 2


def test_issue_negative_position():
    ResultSummary.root = "/fake/root"

    with pytest.raises(ValueError, match="negative lineno"):
        Issue(linter="linter", path="path", message="message", lineno=-1)

    with pytest.raises(ValueError, match="negative column"):
        Issue(linter="linter", path="path", message="message", column=-1)


if __name__ == "__main__":
    mozunit.main()
