





const STATES = [
  {
    shouldBeAdded: true,
    windowState: {
      windows: [
        {
          tabs: [
            {
              entries: [
                {
                  url: "http://example.com",
                  triggeringPrincipal_base64,
                  title: "example.com",
                },
              ],
            },
          ],
          selected: 1,
          _closedTabs: [],
        },
      ],
    },
  },
  {
    shouldBeAdded: false,
    windowState: {
      windows: [
        {
          tabs: [{ entries: [] }],
          _closedTabs: [],
        },
      ],
    },
  },
  {
    shouldBeAdded: false,
    windowState: {
      windows: [
        {
          tabs: [{ entries: [] }],
          _closedTabs: [
            {
              state: {
                entries: [
                  {
                    url: "http://example.com",
                    triggeringPrincipal_base64,
                  },
                ],
                index: 1,
              },
            },
          ],
        },
      ],
    },
  },
  {
    shouldBeAdded: false,
    windowState: {
      windows: [
        {
          tabs: [{ entries: [] }],
          _closedTabs: [],
          extData: { keyname: "pi != " + Math.random() },
        },
      ],
    },
  },
];

add_task(async function test_bug_490040() {
  for (let state of STATES) {
    
    let startingClosedWindowCount = ss.getClosedWindowCount();
    await pushPrefs([
      "browser.sessionstore.max_windows_undo",
      startingClosedWindowCount + 1,
    ]);

    let curClosedWindowCount = ss.getClosedWindowCount();
    let win = await BrowserTestUtils.openNewBrowserWindow();

    let tabRestored = BrowserTestUtils.waitForEvent(
      win.gBrowser.tabContainer,
      "SSTabRestored"
    );
    await setWindowState(win, state.windowState, true);
    await tabRestored;

    await BrowserTestUtils.closeWindow(win);

    is(
      ss.getClosedWindowCount(),
      curClosedWindowCount + (state.shouldBeAdded ? 1 : 0),
      "That window should " +
        (state.shouldBeAdded ? "" : "not ") +
        "be restorable"
    );
  }
});
