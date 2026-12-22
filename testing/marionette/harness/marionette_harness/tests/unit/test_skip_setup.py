



from marionette_harness import MarionetteTestCase, SkipTest


class TestSetUpSkipped(MarionetteTestCase):
    testVar = {"test": "SkipTest"}

    def setUp(self):
        super().setUp()
        try:
            self.testVar["email"]
        except KeyError:
            raise SkipTest("email key not present in dict, skip ...")

    def test_assert(self):
        assert True


class TestSetUpNotSkipped(MarionetteTestCase):
    testVar = {"test": "SkipTest"}

    def setUp(self):
        try:
            self.testVar["test"]
        except KeyError:
            raise SkipTest("email key not present in dict, skip ...")
        super().setUp()

    def test_assert(self):
        assert True
