setup({allow_uncaught_exception: true});

async function loadIframeAndReturnContentWindow(t) {
  const iframe = document.createElement('iframe');
  t.add_cleanup(() => iframe.remove());
  const iframeLoadPromise = new Promise((resolve, reject) => {
    iframe.onload = resolve;
    iframe.onerror = reject;
  });
  document.body.append(iframe);
  await iframeLoadPromise;
  return iframe.contentWindow;
}









promise_test(async t => {
  window.results = [];
  const contentWin = await loadIframeAndReturnContentWindow(t);

  const parentInput = document.createElement('input');
  document.body.append(parentInput);
  t.add_cleanup(() => parentInput.remove());

  
  
  
  
  const thrownError = {message: 'return() error'};
  const onError = t.step_func(e => {
    results.push(`parent error event: ${e.error === thrownError ?
        'same object' : 'different object'}`);
    assert_true(e.filename.endsWith('/observable-from.window.js'),
        `Error is attributed to the subscriber's script, got ${e.filename}`);
    assert_greater_than(e.lineno, 0, 'Error has a line number');
  });
  window.addEventListener('error', onError);
  t.add_cleanup(() => window.removeEventListener('error', onError));

  contentWin.eval(`
    const parentResults = parent.results;
    const input = document.createElement('input');
    document.body.append(input);
    window.addEventListener('error',
        () => parentResults.push('child error event'));
    window.focusChildInput = () => {
      try {
        input.focus();
        parentResults.push('child focus() returned normally');
      } catch (e) {
        parentResults.push('child focus() threw: ' + e.message);
      }
    };
  `);

  parentInput.focus();

  const iterable = {
    [Symbol.iterator]() {
      return {
        next() {
          
          
          contentWin.focusChildInput();
          return {value: 1, done: false};
        },
        return() {
          results.push('return() called');
          throw thrownError;
        },
      };
    },
  };

  
  
  
  Observable.from(iterable).takeUntil(parentInput.when('blur')).subscribe();

  assert_array_equals(results, [
    'return() called',
    'parent error event: same object',
    'child focus() returned normally',
  ]);
}, "from(): Sync iterable: exception thrown by return() during an abort " +
   "triggered from another realm is reported to the subscriber's global, " +
   "not thrown into the other realm");




promise_test(async t => {
  window.results = [];
  const contentWin = await loadIframeAndReturnContentWindow(t);

  const onError = t.unreached_func('No error should be reported to the parent');
  window.addEventListener('error', onError);
  t.add_cleanup(() => window.removeEventListener('error', onError));
  contentWin.addEventListener('error',
      t.unreached_func('No error should be reported to the detached child'));

  const ac = new AbortController();
  window.ac = ac;
  t.add_cleanup(() => {
    delete window.ac;
  });

  contentWin.eval(`
    const parentResults = parent.results;
    Observable.from({
      [Symbol.iterator]() {
        return {
          next() {
            return {value: 1, done: false};
          },
          return() {
            parentResults.push('return() detaching document');
            window.frameElement.remove();
            throw new Error('return() error after detach');
          },
        };
      },
    }).subscribe(() => {
      try {
        parent.ac.abort();
        parentResults.push('abort() returned normally');
      } catch (e) {
        parentResults.push('abort() threw: ' + e.message);
      }
    }, {signal: parent.ac.signal});
  `);

  assert_array_equals(results, [
    'return() detaching document',
    'abort() returned normally',
  ]);
}, "from(): Sync iterable: exception thrown by return() after it detaches " +
   "the document is not reported and does not escape abort()");
