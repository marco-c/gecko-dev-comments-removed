







'use strict';

if (navigator.ml) {
  promise_test(async (t) => {
    const context = await navigator.ml.createContext(contextOptions);
    t.add_cleanup(() => context.destroy());
    const builder = new MLGraphBuilder(context);
    const a = builder.input('A', {dataType: 'float32', shape: []});
    const o = builder.add(a, a);
    const graph = await builder.build({'o': o});
    t.add_cleanup(() => graph.destroy());
    assert_greater_than(graph.devices.length, 0, 'graph.devices is empty.');
  });
} else {
  test(() => assert_implements(navigator.ml, 'missing navigator.ml'));
}
