


"use strict";





const REMOTE_SETTINGS_RESULTS = [
  QuickSuggestTestUtils.ampRemoteSettings({
    keywords: ["fra", "frab"],
    full_keywords: [["frab", 2]],
  }),
  QuickSuggestTestUtils.ampRemoteSettings({
    keywords: ["0.3"],
    full_keywords: [["0.3", 2]],
    score: 0.3,
    url: "https://example.com/amp/0.3",
  }),
  QuickSuggestTestUtils.ampRemoteSettings({
    keywords: ["1.0"],
    full_keywords: [["1.0", 2]],
    score: 1.0,
    url: "https://example.com/amp/1.0",
  }),
  QuickSuggestTestUtils.wikipediaRemoteSettings(),
];

const MERINO_NAVIGATIONAL_SUGGESTION = {
  url: "https://example.com/navigational-suggestion",
  title: "Navigational suggestion",
  provider: "top_picks",
  is_sponsored: false,
  score: 0.25,
  block_id: 0,
  is_top_pick: true,
};

const MERINO_DYNAMIC_WIKIPEDIA_SUGGESTION = {
  url: "https://example.com/dynamic-wikipedia",
  title: "Dynamic Wikipedia suggestion",
  click_url: "https://example.com/click",
  impression_url: "https://example.com/impression",
  advertiser: "dynamic-wikipedia",
  provider: "wikipedia",
  iab_category: "5 - Education",
  block_id: 1,
};


const AMP_ICON_SIZE_TOP_PICK_LARGE = 58;
const AMP_ICON_SIZE_TOP_PICK_SMALL = 28;
const AMP_ICON_SIZE_NON_TOP_PICK = 16;


requestLongerTimeout(5);

add_setup(async function () {
  await PlacesUtils.history.clear();
  await PlacesUtils.bookmarks.eraseEverything();
  await UrlbarTestUtils.formHistory.clear();

  let isAmp = suggestion => suggestion.iab_category == "22 - Shopping";
  await QuickSuggestTestUtils.ensureQuickSuggestInit({
    remoteSettingsRecords: [
      {
        collection: QuickSuggestTestUtils.RS_COLLECTION.AMP,
        type: QuickSuggestTestUtils.RS_TYPE.AMP,
        attachment: REMOTE_SETTINGS_RESULTS.filter(isAmp),
      },
      {
        collection: QuickSuggestTestUtils.RS_COLLECTION.OTHER,
        type: QuickSuggestTestUtils.RS_TYPE.WIKIPEDIA,
        attachment: REMOTE_SETTINGS_RESULTS.filter(s => !isAmp(s)),
      },
    ],
    merinoSuggestions: [],
  });

  
  UrlbarPrefs.set("quicksuggest.online.enabled", false);

  await SpecialPowers.pushPrefEnv({
    set: [["browser.urlbar.suggest.engines", false]],
  });
});


add_task(async function nonSponsored() {
  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "wikipedia",
  });
  await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: false,
    url: "https://example.com/wikipedia",
  });

  let row = await UrlbarTestUtils.waitForAutocompleteResultAt(window, 1);
  Assert.ok(!row.hasAttribute("sponsored"));

  await UrlbarTestUtils.promisePopupClose(window);
});


add_task(async function wikipediaReason() {
  await SpecialPowers.pushPrefEnv({
    set: [["browser.urlbar.uiImprovements2098337.featureGate", true]],
  });

  await EventUtils.promiseNativeMouseEvent({
    type: "mousemove",
    target: gURLBar.inputField,
    offsetX: 0,
    offsetY: 0,
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "wikipedia",
  });
  let { element } = await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: false,
    url: "https://example.com/wikipedia",
  });
  let { row } = element;

  let results = gURLBar.view.panel.querySelector(".urlbarView-results");
  Assert.ok(
    !results.hasAttribute("wrap"),
    "The results should not wrap initially"
  );

  let title = row.querySelector(".urlbarView-title");
  Assert.equal(title.textContent, "wikipedia");

  let subtitle = row.querySelector(".urlbarView-subtitle");
  Assert.equal(subtitle.textContent, "Wikipedia Suggestion");

  let reason = row.querySelector(".urlbarView-reason");
  Assert.deepEqual(
    document.l10n.getAttributes(reason),
    { id: "urlbar-result-suggestion-recommended", args: null },
    "The reason should have the expected l10n"
  );
  Assert.ok(
    BrowserTestUtils.isVisible(reason),
    "The reason should be visible when the row is not selected"
  );

  let url = row.querySelector(".urlbarView-url");
  Assert.equal(url.textContent, "example.com/wikipedia");
  Assert.ok(
    BrowserTestUtils.isHidden(url),
    "The URL should be hidden when the row is not selected"
  );

  let body = row.querySelector(".urlbarView-row-body");
  let bodyWidth = body.getBoundingClientRect().width;

  EventUtils.synthesizeKey("KEY_ArrowDown");
  Assert.equal(UrlbarTestUtils.getSelectedRowIndex(window), 1);
  Assert.equal(
    body.getBoundingClientRect().width,
    bodyWidth,
    "The row body width should not change when the row is selected"
  );
  Assert.ok(
    BrowserTestUtils.isVisible(url),
    "The URL should be visible when the row is selected"
  );
  Assert.ok(
    BrowserTestUtils.isVisible(reason),
    "The reason should be visible when the row is selected"
  );
  Assert.greaterOrEqual(
    Math.round(url.getBoundingClientRect().left),
    Math.round(reason.getBoundingClientRect().right),
    "The URL should follow the reason"
  );

  UrlbarTestUtils.setSelectedRowIndex(window, 0);
  results.toggleAttribute("wrap", true);

  let rowHeight = row.getBoundingClientRect().height;
  let reasonRect = reason.getBoundingClientRect();
  Assert.greaterOrEqual(
    reasonRect.top,
    title.getBoundingClientRect().bottom,
    "The reason should be on the second line when the row wraps"
  );
  Assert.ok(
    BrowserTestUtils.isVisible(reason),
    "The reason should be visible when the wrapped row is not selected"
  );
  Assert.ok(
    BrowserTestUtils.isHidden(url),
    "The URL should be hidden when the wrapped row is not selected"
  );

  UrlbarTestUtils.setSelectedRowIndex(window, 1);
  Assert.ok(
    BrowserTestUtils.isVisible(url),
    "The URL should be visible when the wrapped row is selected"
  );
  Assert.ok(
    BrowserTestUtils.isVisible(reason),
    "The reason should be visible when the wrapped row is selected"
  );
  Assert.equal(
    url.getBoundingClientRect().top,
    reasonRect.top,
    "The URL should be on the same line as the reason"
  );
  Assert.equal(
    row.getBoundingClientRect().height,
    rowHeight,
    "The row height should not change when the wrapped row is selected"
  );

  results.removeAttribute("wrap");
  await UrlbarTestUtils.promisePopupClose(window);
  await SpecialPowers.popPrefEnv();
});


add_task(async function ampReason() {
  await SpecialPowers.pushPrefEnv({
    set: [["browser.urlbar.uiImprovements2098337.featureGate", true]],
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "fra",
  });
  let { element } = await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: true,
    url: "https://example.com/amp",
  });
  let { row } = element;
  Assert.equal(row.querySelector(".urlbarView-title").textContent, "frab");
  Assert.equal(
    row.querySelector(".urlbarView-subtitle").textContent,
    "Amp Suggestion"
  );

  Assert.ok(row.hasAttribute("has-reason"), "The row should have a reason");
  Assert.ok(!row.hasAttribute("has-url"), "The row should not show a URL");

  let results = gURLBar.view.panel.querySelector(".urlbarView-results");
  let title = row.querySelector(".urlbarView-title");
  let reason = row.querySelector(".urlbarView-reason");
  let separator = row.querySelector(".urlbarView-title-separator");
  Assert.deepEqual(
    document.l10n.getAttributes(reason),
    { id: "urlbar-result-action-sponsored", args: null },
    "The reason should have the expected l10n"
  );
  Assert.ok(BrowserTestUtils.isVisible(reason), "The reason should be visible");
  Assert.notEqual(
    window.getComputedStyle(separator, "::before").marginInlineStart,
    "0px",
    "The separator should precede the reason when the row is not wrapped"
  );
  Assert.less(
    reason.getBoundingClientRect().top,
    title.getBoundingClientRect().bottom,
    "The reason should be on the first line when the row is not wrapped"
  );

  results.toggleAttribute("wrap", true);
  Assert.greaterOrEqual(
    reason.getBoundingClientRect().top,
    title.getBoundingClientRect().bottom,
    "The reason should be on the second line when the row wraps"
  );
  Assert.equal(
    window.getComputedStyle(separator).display,
    "none",
    "The separator should be hidden when the reason is on the second line"
  );
  results.removeAttribute("wrap");

  await UrlbarTestUtils.promisePopupClose(window);
  await SpecialPowers.popPrefEnv();
});



add_task(async function ampTopPickReason() {
  await SpecialPowers.pushPrefEnv({
    set: [["browser.urlbar.uiImprovements2098337.featureGate", true]],
  });
  const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
    quickSuggestAmpTopPickCharThreshold: 3,
    quickSuggestAmpTopPickScoreForLargeIcon: "1.0",
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "1.0",
  });
  let { element: resultElement } =
    await QuickSuggestTestUtils.assertIsQuickSuggest({
      window,
      index: 1,
      isSponsored: true,
      isBestMatch: true,
      bestMatchType: UrlbarShared.BEST_MATCH_TYPE.LARGE,
      url: "https://example.com/amp/1.0",
    });
  let { row } = resultElement;

  let title = row.querySelector(".urlbarView-title");
  let reason = row.querySelector(".urlbarView-reason");
  let description = row.querySelector(".urlbarView-row-body-description");
  Assert.ok(
    !row.querySelector(".urlbarView-subtitle").textContent,
    "The subtitle should be empty"
  );
  Assert.equal(
    description.textContent,
    "Amp Suggestion",
    "The ad text should be in the description"
  );
  Assert.less(
    reason.getBoundingClientRect().top,
    title.getBoundingClientRect().bottom,
    "The reason should be on the first line"
  );
  Assert.greaterOrEqual(
    description.getBoundingClientRect().top,
    title.getBoundingClientRect().bottom,
    "The ad text should be on the second line"
  );
  Assert.equal(
    window.getComputedStyle(description).whiteSpace,
    "nowrap",
    "The ad text should not wrap"
  );
  for (let element of [
    row.querySelector(".urlbarView-row-body-top"),
    description,
  ]) {
    Assert.notEqual(
      window.getComputedStyle(element).maskImage,
      "none",
      "The line should fade out at its end"
    );
  }
  Assert.equal(
    window.getComputedStyle(title).fontSize,
    window.getComputedStyle(description).fontSize,
    "The title and the ad text should have the same font size"
  );

  let results = gURLBar.view.panel.querySelector(".urlbarView-results");
  results.toggleAttribute("wrap", true);
  Assert.less(
    reason.getBoundingClientRect().top,
    title.getBoundingClientRect().bottom,
    "The reason should stay on the first line when the row wraps"
  );
  results.removeAttribute("wrap");

  info("Narrow the row so that the first line overflows");
  let bodyTop = row.querySelector(".urlbarView-row-body-top");
  row.style.maxWidth = "150px";
  Assert.greater(
    reason.getBoundingClientRect().right,
    bodyTop.getBoundingClientRect().right,
    "The reason should be clipped with the end of the first line"
  );
  row.style.maxWidth = "";

  await UrlbarTestUtils.promisePopupClose(window);
  await cleanUpNimbus();
  await SpecialPowers.popPrefEnv();
});



add_task(async function ampTopPickLegacyLayout() {
  await SpecialPowers.pushPrefEnv({
    set: [["browser.urlbar.uiImprovements2098337.featureGate", false]],
  });
  const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
    quickSuggestAmpTopPickCharThreshold: 3,
    quickSuggestAmpTopPickScoreForLargeIcon: "1.0",
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "1.0",
  });
  let { element } = await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: true,
    isBestMatch: true,
    bestMatchType: UrlbarShared.BEST_MATCH_TYPE.LARGE,
    url: "https://example.com/amp/1.0",
  });
  let { row } = element;

  for (let selector of [
    ".urlbarView-row-body-top",
    ".urlbarView-row-body-description",
  ]) {
    let style = window.getComputedStyle(row.querySelector(selector));
    Assert.equal(style.maskImage, "none", `${selector} should not fade out`);
    Assert.equal(style.overflow, "visible", `${selector} should not clip`);
  }
  Assert.equal(
    window.getComputedStyle(
      row.querySelector(".urlbarView-row-body-description")
    ).whiteSpace,
    "normal",
    "The description should wrap"
  );

  await UrlbarTestUtils.promisePopupClose(window);
  await cleanUpNimbus();
  await SpecialPowers.popPrefEnv();
});


add_task(async function sponsoredPriority() {
  const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
    quickSuggestSponsoredPriority: true,
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "fra",
  });
  await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: true,
    isBestMatch: true,
    bestMatchType: UrlbarShared.BEST_MATCH_TYPE.SMALL,
    url: "https://example.com/amp",
  });

  let row = await UrlbarTestUtils.waitForAutocompleteResultAt(window, 1);
  if (!UrlbarPrefs.get("uiImprovements2098337.featureGate")) {
    Assert.ok(row.hasAttribute("sponsored"));
  }

  
  let before = window.getComputedStyle(row, "::before");
  Assert.equal(before.content, "none", "::before.content is none");
  Assert.ok(!row.hasAttribute("label"), "Row should not have a group label");

  await UrlbarTestUtils.promisePopupClose(window);
  await cleanUpNimbus();
});


add_task(async function sponsoredPriorityButNotSponsoredSuggestion() {
  const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
    quickSuggestSponsoredPriority: true,
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "wikipedia",
  });
  await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: false,
    url: "https://example.com/wikipedia",
  });

  let row = await UrlbarTestUtils.waitForAutocompleteResultAt(window, 1);
  let before = window.getComputedStyle(row, "::before");
  Assert.equal(
    before.content,
    '"Firefox Suggest"',
    "::before.content is enabled"
  );
  Assert.equal(
    row.getAttribute("label"),
    "Firefox Suggest",
    "Row has general group label for quick suggest"
  );

  await UrlbarTestUtils.promisePopupClose(window);
  await cleanUpNimbus();
});



add_task(async function ampTopPickCharThreshold_meetsThreshold() {
  
  
  
  let query = "fra";
  const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
    quickSuggestAmpTopPickCharThreshold: query.length,
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: query,
  });
  await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: true,
    isBestMatch: true,
    bestMatchType: UrlbarShared.BEST_MATCH_TYPE.SMALL,
    url: "https://example.com/amp",
  });

  let row = await UrlbarTestUtils.waitForAutocompleteResultAt(window, 1);

  
  let before = window.getComputedStyle(row, "::before");
  Assert.equal(before.content, "none", "::before.content is none");
  Assert.ok(!row.hasAttribute("label"), "Row should not have a group label");

  await UrlbarTestUtils.promisePopupClose(window);
  await cleanUpNimbus();
});



add_task(async function ampTopPickCharThreshold_belowThreshold() {
  
  
  let queryAndFullKeyword = "frab";
  const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
    quickSuggestAmpTopPickCharThreshold: 100,
  });

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: queryAndFullKeyword,
  });
  await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: true,
    url: "https://example.com/amp",
  });

  let row = await UrlbarTestUtils.waitForAutocompleteResultAt(window, 1);
  Assert.ok(
    !row.querySelector(".urlbarView-title > strong"),
    "Since the full keyword was matched, the title shouldn't have any bold text"
  );

  
  let before = window.getComputedStyle(row, "::before");
  Assert.equal(
    before.content,
    '"Firefox Suggest"',
    "::before.content is enabled"
  );
  Assert.equal(
    row.getAttribute("label"),
    "Firefox Suggest",
    "Row has 'Firefox Suggest' group label"
  );

  await UrlbarTestUtils.promisePopupClose(window);
  await cleanUpNimbus();
});


add_task(async function resultMenu_manage_sponsored() {
  await doManageTest({
    input: "fra",
    index: 1,
  });
});


add_task(async function resultMenu_manage_nonSponsored() {
  await doManageTest({
    input: "wikipedia",
    index: 1,
  });
});


add_task(async function resultMenu_manage_navigational() {
  
  await SpecialPowers.pushPrefEnv({
    set: [
      ["browser.urlbar.quicksuggest.online.available", true],
      ["browser.urlbar.quicksuggest.online.enabled", true],
    ],
  });

  MerinoTestUtils.server.response.body.suggestions = [
    MERINO_NAVIGATIONAL_SUGGESTION,
  ];

  await doManageTest({
    input: "test",
    index: 1,
  });

  await SpecialPowers.popPrefEnv();
});


add_task(async function resultMenu_manage_dynamicWikipedia() {
  
  await SpecialPowers.pushPrefEnv({
    set: [
      ["browser.urlbar.quicksuggest.online.available", true],
      ["browser.urlbar.quicksuggest.online.enabled", true],
    ],
  });
  MerinoTestUtils.server.response.body.suggestions = [
    MERINO_DYNAMIC_WIKIPEDIA_SUGGESTION,
  ];

  await doManageTest({
    input: "test",
    index: 1,
  });

  await SpecialPowers.popPrefEnv();
});


add_task(async function resultMenu_learn_more_sponsored() {
  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: "fra",
  });

  info("Selecting Learn more item from the result menu");
  let tabOpenPromise = BrowserTestUtils.waitForNewTab(
    gBrowser,
    Services.urlFormatter.formatURLPref("app.support.baseURL") +
      "awesome-bar-result-menu"
  );
  await UrlbarTestUtils.openResultMenuAndClickItem(window, "help", {
    resultIndex: 1,
  });
  info("Waiting for Learn more link to open in a new tab");
  await tabOpenPromise;
  gBrowser.removeCurrentTab();

  await UrlbarTestUtils.promisePopupClose(window);
});



add_task(async function ampTopPickScoreForLargeIcon() {
  const TEST_DATA = [
    {
      topPick: true,
      scoreForLargeIcon: "1.0",
      query: "0.3",
      expected: {
        bestMatchType: UrlbarShared.BEST_MATCH_TYPE.SMALL,
        url: "https://example.com/amp/0.3",
      },
    },

    {
      topPick: true,
      scoreForLargeIcon: "1.0",
      query: "1.0",
      expected: {
        bestMatchType: UrlbarShared.BEST_MATCH_TYPE.LARGE,
        url: "https://example.com/amp/1.0",
      },
    },

    {
      topPick: true,
      scoreForLargeIcon: "",
      query: "1.0",
      expected: {
        bestMatchType: UrlbarShared.BEST_MATCH_TYPE.SMALL,
        url: "https://example.com/amp/1.0",
      },
    },

    {
      topPick: false,
      scoreForLargeIcon: "1.0",
      query: "1.0",
      expected: {
        bestMatchType: UrlbarShared.BEST_MATCH_TYPE.NONE,
        url: "https://example.com/amp/1.0",
      },
    },

    {
      topPick: false,
      scoreForLargeIcon: "",
      query: "1.0",
      expected: {
        bestMatchType: UrlbarShared.BEST_MATCH_TYPE.NONE,
        url: "https://example.com/amp/1.0",
      },
    },
  ];

  for (let { topPick, scoreForLargeIcon, query, expected } of TEST_DATA) {
    const cleanUpNimbus = await UrlbarTestUtils.initNimbusFeature({
      quickSuggestAmpTopPickScoreForLargeIcon: scoreForLargeIcon,
    });
    await doTopPickTest({ topPick, query, expected });
    await cleanUpNimbus();
  }
});

async function doTopPickTest({ query, topPick, expected }) {
  if (topPick) {
    UrlbarPrefs.set("quicksuggest.ampTopPickCharThreshold", 1);
  }

  await UrlbarTestUtils.promiseAutocompleteResultPopup({
    window,
    value: query,
  });

  await QuickSuggestTestUtils.assertIsQuickSuggest({
    window,
    index: 1,
    isSponsored: true,
    isBestMatch: topPick,
    bestMatchType: expected.bestMatchType,
    url: expected.url,
  });

  let row = await UrlbarTestUtils.waitForAutocompleteResultAt(window, 1);
  let icon = row.querySelector(".urlbarView-favicon");

  let expectedSize;
  switch (expected.bestMatchType) {
    case UrlbarShared.BEST_MATCH_TYPE.NONE:
      expectedSize = AMP_ICON_SIZE_NON_TOP_PICK;
      break;
    case UrlbarShared.BEST_MATCH_TYPE.SMALL:
      expectedSize = AMP_ICON_SIZE_TOP_PICK_SMALL;
      break;
    case UrlbarShared.BEST_MATCH_TYPE.LARGE:
      expectedSize = AMP_ICON_SIZE_TOP_PICK_LARGE;
      break;
  }

  let { width, height } = window.getComputedStyle(icon);
  Assert.equal(
    width,
    `${expectedSize}px`,
    "style.width should have expected value"
  );
  Assert.equal(
    height,
    `${expectedSize}px`,
    "style.height should have expected value"
  );

  
  let iconRect = icon.getBoundingClientRect();
  Assert.equal(
    iconRect.width,
    expectedSize,
    "Icon bounding width should have expected value"
  );
  Assert.equal(
    iconRect.height,
    expectedSize,
    "Icon bounding height should have expected value"
  );

  await UrlbarTestUtils.promisePopupClose(window);
  UrlbarPrefs.clear("quicksuggest.ampTopPickCharThreshold");
}
