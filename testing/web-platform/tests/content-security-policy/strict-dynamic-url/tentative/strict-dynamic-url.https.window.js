







promise_test(async t => {
  
  
  const inlineScriptHash = "F8UqObF6TSi2W4dDcDzAOAplJkYovBE6JpJjsZJy5HA=";
  const policy = `script-src 'nonce-forinlinescript' 'strict-dynamic-url' ` +
    `'sha256-${inlineScriptHash}'`;

  const result = await load_frame(t,
      get_support_url(test_type, 'iframe_inline', policy));
  assert_equals(result, 'SCRIPT_RAN');
}, "strict-dynamic-url should allow script dynamically inserted by an inline script allowed by its hash");




const SCRIPT_URL = new URL("support/externalScript.js", location.href).href;
const SCRIPT_BLOCKED = `CSP_VIOLATION script-src-elem ${SCRIPT_URL}`;




for (const [name, source] of [["'self'", "'self'"],
                              ["a host-source", location.origin],
                              ["a scheme-source", "https:"]]) {
  promise_test(async t => {
    const policy = `script-src 'strict-dynamic-url' ${source}`;

    const result = await load_frame(t,
        get_support_url(test_type, 'iframe_parser_inserted', policy));
    assert_equals(result, 'SCRIPT_RAN');
  }, `strict-dynamic-url should not make ${name} be ignored for a parser-inserted script`);
}


promise_test(async t => {
  const policy = `script-src 'nonce-forinlinescript' 'strict-dynamic' ` +
    `'strict-dynamic-url' 'self'`;

  const result = await load_frame(t,
      get_support_url(test_type, 'iframe_parser_inserted', policy));
  assert_equals(result, SCRIPT_BLOCKED);
}, "strict-dynamic-url should not make 'strict-dynamic' allow a parser-inserted script");



promise_test(async t => {
  const policy = `script-src 'self' 'unsafe-inline' 'strict-dynamic-url'`;

  const result = await load_frame(t,
      get_support_url(test_type, 'iframe_unsafe_inline', policy));
  assert_equals(result, 'CSP_VIOLATION script-src-elem inline');
}, "strict-dynamic-url should make 'unsafe-inline' be ignored for an inline script");



for (const [method, expected] of [["createElement", 'SCRIPT_RAN'],
                                  ["document.write", SCRIPT_BLOCKED]]) {
  promise_test(async t => {
    const policy = `script-src 'nonce-forinlinescript' 'strict-dynamic-url'`;

    const result = await load_frame(t, get_support_url(
        test_type, 'iframe_insert_by_nonce', policy, {method}));
    assert_equals(result, expected);
  }, `strict-dynamic-url should ${expected == 'SCRIPT_RAN' ? '' : 'not '}` +
     `allow script inserted with ${method} by an inline script allowed by ` +
     `its nonce`);
}
