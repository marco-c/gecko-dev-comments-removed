



do_get_profile();

const { GetUserMemoriesTool } = ChromeUtils.importESModule(
  "moz-src:///browser/components/aiwindow/models/tools/GetUserMemoriesTool.sys.mjs"
);
const { MESSAGE_ROLE } = ChromeUtils.importESModule(
  "moz-src:///browser/components/aiwindow/models/Conversation.sys.mjs"
);

add_task(async function test_getUserMemories_sets_security_flags() {
  const conversation = makeMemoriesConversation();
  await GetUserMemoriesTool.execute({}, { conversation });
  conversation.securityProperties.commit();
  Assert.equal(
    conversation.securityProperties.privateData,
    true,
    "private_data set"
  );
  Assert.equal(
    conversation.securityProperties.untrustedInput,
    false,
    "untrusted_input not set"
  );
});

add_task(async function test_getUserMemories_allowed_when_flags_set() {
  const conversation = makeMemoriesConversation({
    privateData: true,
    untrustedInput: true,
  });
  const outcome = await GetUserMemoriesTool.execute({}, { conversation });

  Assert.ok(Array.isArray(outcome.result), "returns array, not a refusal");
  Assert.ok(!outcome.refused, "not refused");
});

add_task(async function test_getUserMemories_refused_when_memories_disabled() {
  const conversation = makeMemoriesConversation();
  conversation.messages.push({
    role: MESSAGE_ROLE.USER,
    memoriesEnabled: false,
  });
  const outcome = await GetUserMemoriesTool.execute({}, { conversation });

  Assert.equal(outcome.refused, "memories_disabled");
  Assert.ok(
    outcome.result.startsWith("ERROR: get_user_memories tool call error:"),
    "returns the disabled-memories error"
  );
  conversation.securityProperties.commit();
  Assert.equal(
    conversation.securityProperties.privateData,
    false,
    "private_data not set"
  );
});





function makeMemoriesConversation(flags) {
  return Object.assign(makeConversation(flags), { messages: [] });
}
