


async_test(t => {
  const source = new EventSource("resources/last-event-id.py?idvalue=1&reset=1");
  t.add_cleanup(() => source.close());

  
  
  let count = 0;
  source.onmessage = t.step_func(event => {
    ++count;
    if (count === 1) {
      assert_equals(event.data, "hello");
      assert_equals(event.lastEventId, "1");
    } else if (count === 2) {
      assert_equals(event.data, "1", "The first reconnect sends Last-Event-ID");
      assert_equals(event.lastEventId, "");
    } else {
      assert_equals(event.data, "hello", "The second reconnect omits Last-Event-ID");
      assert_equals(event.lastEventId, "1");
      t.done();
    }
  });
}, "An empty id field clears the Last-Event-ID header on the next reconnect");
