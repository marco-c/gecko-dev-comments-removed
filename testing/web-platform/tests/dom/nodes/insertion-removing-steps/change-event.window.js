




promise_test(async () => {
  const input = document.body.appendChild(document.createElement('input'));
  let changeCalled = false;
  input.onchange = () => {
    changeCalled = true;
  };
  input.focus();
  await test_driver.send_keys(input, 'a');
  input.remove();
  assert_false(changeCalled, 'Change event was not fired');
}, '<input> element does not fire change event upon DOM removal');

promise_test(async () => {
  const textarea =
      document.body.appendChild(document.createElement('textarea'));
  let changeCalled = false;
  textarea.onchange = () => {
    changeCalled = true;
  };
  textarea.focus();
  await test_driver.send_keys(textarea, 'a');
  textarea.remove();
  assert_false(changeCalled, 'Change event was not fired');
}, '<textarea> element does not fire change event upon DOM removal');

promise_test(async (t) => {
  const input = document.createElement('input');
  input.type = 'date';
  input.value = '2026-01-01';
  document.body.appendChild(input);
  t.add_cleanup(() => input.remove());

  let inputCalled = false;
  let changeCalledDuringRemove = false;
  let removing = false;
  input.oninput = () => {
    inputCalled = true;
    removing = true;
    input.remove();
    removing = false;
  };
  input.onchange = () => {
    if (removing) {
      changeCalledDuringRemove = true;
    }
  };
  input.focus();
  
  
  await test_driver.send_keys(input, '\uE013');
  assert_true(inputCalled, 'Input event was fired');
  assert_false(changeCalledDuringRemove, 'Change event was not fired');
}, '<input type="date"> element does not fire change event upon DOM removal');
