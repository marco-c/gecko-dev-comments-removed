





do_get_profile();

const { SearchBrowsingHistoryTool } = ChromeUtils.importESModule(
  "moz-src:///browser/components/aiwindow/models/tools/SearchBrowsingHistoryTool.sys.mjs"
);








add_task(async function test_searchBrowsingHistory_wrapper() {
  const output = await searchBrowsingHistory(
    {
      searchTerm: "",
      startTs: null,
      endTs: null,
      historyLimit: 15,
    },
    makeConversation()
  );

  Assert.equal(output.searchTerm, "", "searchTerm match");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");

  
  Assert.ok(!("error" in output), "no error field present");

  
  Assert.ok("count" in output, "count field present");
  Assert.equal(output.count, output.results.length, "count matches results");
});








add_task(async function test_searchBrowsingHistory_wrapper_no_args() {
  const output = await searchBrowsingHistory(undefined, makeConversation());

  Assert.ok("searchTerm" in output, "searchTerm field present");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");

  
  Assert.ok(
    "error" in output || "message" in output,
    "error or message present"
  );
});


add_task(async function test_searchBrowsingHistory_wrapper_undefined_args() {
  const output = await searchBrowsingHistory(undefined, makeConversation());

  Assert.ok("searchTerm" in output, "searchTerm field present");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");
  Assert.ok(
    "error" in output || "message" in output,
    "error or message present"
  );
});


add_task(async function test_searchBrowsingHistory_wrapper_null_args() {
  const output = await searchBrowsingHistory(null, makeConversation());

  Assert.ok("searchTerm" in output, "searchTerm field present");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");
  Assert.ok(
    "error" in output || "message" in output,
    "error or message present"
  );
});


add_task(async function test_searchBrowsingHistory_wrapper_string_args() {
  const output = await searchBrowsingHistory("mozilla", makeConversation());

  Assert.ok("searchTerm" in output, "searchTerm field present");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");
  Assert.ok(
    "error" in output || "message" in output,
    "error or message present"
  );
});


add_task(async function test_searchBrowsingHistory_wrapper_number_args() {
  const output = await searchBrowsingHistory(123, makeConversation());

  Assert.ok("searchTerm" in output, "searchTerm field present");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");
  Assert.ok(
    "error" in output || "message" in output,
    "error or message present"
  );
});

add_task(async function test_searchBrowsingHistory_sets_security_flags() {
  const conversation = makeConversation();
  await searchBrowsingHistory({}, conversation);
  conversation.securityProperties.commit();
  Assert.equal(
    conversation.securityProperties.privateData,
    true,
    "private_data flag set"
  );
  Assert.equal(
    conversation.securityProperties.untrustedInput,
    false,
    "untrusted_input not set"
  );
});

add_task(async function test_searchBrowsingHistory_allowed_when_flags_set() {
  const conversation = makeConversation({
    privateData: true,
    untrustedInput: true,
  });
  const output = await searchBrowsingHistory({}, conversation);

  Assert.ok("results" in output, "returns results, not a refusal");
});


add_task(async function test_searchBrowsingHistory_wrapper_boolean_args() {
  const output = await searchBrowsingHistory(true, makeConversation());

  Assert.ok("searchTerm" in output, "searchTerm field present");
  Assert.ok("results" in output, "results field present");
  Assert.ok(Array.isArray(output.results), "results is an array");
  Assert.ok(
    "error" in output || "message" in output,
    "error or message present"
  );
});






async function searchBrowsingHistory(params, conversation) {
  const { result } = await SearchBrowsingHistoryTool.execute(params, {
    conversation,
  });
  return result;
}
