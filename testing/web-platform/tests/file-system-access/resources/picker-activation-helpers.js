'use strict';

const kPickerMethods = [
  'showOpenFilePicker',
  'showSaveFilePicker',
  'showDirectoryPicker',
];

function waitForMessage(test, expectedSource, predicate) {
  return new Promise(resolve => {
    const onMessage = event => {
      if (event.source !== expectedSource || !event.data ||
          !predicate(event.data)) {
        return;
      }
      window.removeEventListener('message', onMessage);
      resolve(event.data);
    };
    window.addEventListener('message', onMessage);
    test.add_cleanup(() => window.removeEventListener('message', onMessage));
  });
}

async function clickSubframeAndWaitForResult(iframe, resultPromise) {
  
  
  const kNoResult = Symbol('no-result');
  for (let attempt = 0; attempt < 10; attempt++) {
    await test_driver.click(iframe);
    
    
    const result = await Promise.race([
      resultPromise,
      waitForAtLeastOneFrame()
          .then(() => waitForAtLeastOneFrame())
          .then(() => kNoResult),
    ]);
    if (result !== kNoResult) {
      return result;
    }
  }
  return await resultPromise;
}

function assertPickerRejectedWithSecurityError(method, result) {
  assert_not_equals(
      result.type, 'error',
      `Unexpected error while invoking ${method}: ${result.message}`);
  assert_true(
      result.hadActivation,
      `Expected transient user activation before calling ${method}`);
  assert_equals(result.outcome, 'rejected', `${method} should reject`);
  assert_true(
      result.isDOMException, `${method} should reject with DOMException`);
  assert_equals(
      result.errorName, 'SecurityError',
      `${method} should reject with SecurityError`);
}





async function verifyPickerRejectsWithActivationInIframe(
    test, method, src, {expectedOrigin, sandbox}) {
  const iframe = document.createElement('iframe');
  iframe.width = '200';
  iframe.height = '100';
  if (sandbox !== undefined) {
    iframe.sandbox = sandbox;
  }
  iframe.src = src;

  document.body.appendChild(iframe);
  test.add_cleanup(() => iframe.remove());

  const ready = await waitForMessage(
      test, iframe.contentWindow, msg => msg.type === 'ready');
  assert_equals(
      ready.origin, expectedOrigin, 'Expected subframe origin to match');
  
  
  await waitForAtLeastOneFrame();

  const armedPromise = waitForMessage(
      test, iframe.contentWindow,
      msg => msg.type === 'armed' && msg.method === method);
  iframe.contentWindow.postMessage({type: 'arm', method}, '*');
  await armedPromise;

  const resultPromise = waitForMessage(
      test, iframe.contentWindow,
      msg => msg.type === 'result' && msg.method === method);
  const result = await clickSubframeAndWaitForResult(iframe, resultPromise);
  assertPickerRejectedWithSecurityError(method, result);
}




async function verifyPickerRejectsWithActivationInOpenedWindow(
    test, method, url, {expectedOrigin}) {
  const childWindow = window.open(url);
  assert_not_equals(childWindow, null, 'window.open() should succeed');
  test.add_cleanup(() => childWindow.close());

  const ready =
      await waitForMessage(test, childWindow, msg => msg.type === 'ready');
  assert_equals(
      ready.origin, expectedOrigin, 'Expected opened window origin to match');

  const resultPromise = waitForMessage(
      test, childWindow,
      msg => (msg.type === 'result' || msg.type === 'error') &&
          msg.method === method);
  childWindow.postMessage({type: 'run-blessed', method}, '*');
  const result = await resultPromise;
  assertPickerRejectedWithSecurityError(method, result);
}
