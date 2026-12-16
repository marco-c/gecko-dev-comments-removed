


"use strict";

const { formAutofillStorage } = ChromeUtils.importESModule(
  "resource://autofill/FormAutofillStorage.sys.mjs"
);
const { FormHistory } = ChromeUtils.importESModule(
  "resource://gre/modules/FormHistory.sys.mjs"
);

const ADDRESSES_ENABLED_PREF = "extensions.formautofill.addresses.enabled";

const SAVED_NAME = "Ana Souza";
const SAVED_EMAIL = "ana@example.com";
const TYPED_NAME = "Typed Name";
const TYPED_EMAIL = "typed@example.com";



const FORM_HISTORY_ENTRIES = [
  { fieldname: "name", value: TYPED_NAME },
  { fieldname: "email", value: TYPED_EMAIL },
];







async function saveStoredValues(...addresses) {
  await formAutofillStorage.initialize();
  const [preferredAddress, ...otherAddresses] = addresses;
  const guid = await formAutofillStorage.addresses.add(preferredAddress);
  for (const address of otherAddresses) {
    await formAutofillStorage.addresses.add(address);
  }
  await formAutofillStorage.addresses.notifyUsed(guid);

  onTestFinished(() => formAutofillStorage.addresses.removeAll());
  await FormHistory.update(
    FORM_HISTORY_ENTRIES.map(entry => ({ op: "add", ...entry }))
  );
  onTestFinished(() =>
    FormHistory.update(
      FORM_HISTORY_ENTRIES.map(entry => ({ op: "remove", ...entry }))
    )
  );
}










function respondWithTokenFills(engine) {
  return respondWithGeneratedFields(engine, [
    { action: "fill_from_token", value: "§EMAIL_1§", confidence: "high" },
    { action: "fill_from_token", value: "§NAME_1§", confidence: "high" },
  ]);
}







async function getReviewedValues(reviewBrowser) {
  const snapshot = await getFormReviewSnapshot(reviewBrowser);
  return snapshot.fields.map(field => [field.name, field.value]);
}








async function getReviewedValuesForForm(context) {
  const { dialog, reviewBrowser } = await openFormReview(context);
  await respondWithTokenFills(context.engine);
  await waitForFormReviewState(reviewBrowser, FORM_REVIEW_STATES.REVIEW);

  const values = await getReviewedValues(reviewBrowser);

  const dialogClosed = waitForFormReviewClose(context.win, dialog);
  await BrowserTestUtils.synthesizeKey("KEY_Escape", {}, reviewBrowser);
  await dialogClosed;

  return values;
}

describe("Smart Form Fill stored value candidates", () => {
  describe("with a saved name", () => {
    beforeEach(() =>
      saveStoredValues(
        { name: SAVED_NAME, country: "US" },
        { email: SAVED_EMAIL, country: "US" }
      )
    );

    const context = useFormReviewTest();

    it("uses one saved address and falls back to form history for missing fields", async () => {
      Assert.deepEqual(
        await getReviewedValuesForForm(context),
        [
          ["email", TYPED_EMAIL],
          ["name", SAVED_NAME],
        ],
        "The selected address supplies the name, and form history supplies the email even though another address has one"
      );
    });
  });

  describe("with saved addresses disabled", () => {
    beforeEach(() =>
      saveStoredValues({
        name: SAVED_NAME,
        email: SAVED_EMAIL,
        country: "US",
      })
    );

    const context = useFormReviewTest();
    usePrefs([[ADDRESSES_ENABLED_PREF, false]]);

    it("offers nothing from the saved addresses when they are disabled", async () => {
      Assert.deepEqual(
        await getReviewedValuesForForm(context),
        [
          ["email", TYPED_EMAIL],
          ["name", TYPED_NAME],
        ],
        "Both fields fall back to form history when address autofill is off"
      );
    });
  });
});
