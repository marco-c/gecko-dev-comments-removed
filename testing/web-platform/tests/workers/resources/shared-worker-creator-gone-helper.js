'use strict';









const extendedLifetime =
    new URL(location).searchParams.get('extendedLifetime') === 'true';
const variant = extendedLifetime ? 'with extendedLifetime' :
                                   'kept alive by another document';





const connectAndRequest = async (url, options, request) => {
  const worker = new SharedWorker(url, options);
  worker.port.start();
  return new Promise(resolve => {
    const listener = event => {
      if (event.data.reqid === request.reqid) {
        worker.port.removeEventListener('message', listener);
        resolve(event.data);
      }
    };
    worker.port.addEventListener('message', listener);
    worker.port.postMessage(request);
  });
};





async function sharedWorkerWithoutCreator(t, requestsFromCreator = []) {
  const url = `/workers/resources/shared-worker-creator-gone.js?${token()}`;
  const options = {extendedLifetime};
  const request = r =>
      connectAndRequest(url, options, Object.assign({reqid: token()}, r));

  const ctx = new RemoteContext(token());
  const popup = window.open(remoteExecutorUrl(ctx.context_id));
  t.add_cleanup(() => popup.close());
  for (const r of [{op: 'ping'}, ...requestsFromCreator]) {
    const response = await ctx.execute_script(
        connectAndRequest, [url, options, Object.assign({reqid: token()}, r)]);
    assert_equals(response.status, 'OK', `${r.op} from the creator`);
  }

  if (!extendedLifetime) {
    const response = await request({op: 'ping'});
    assert_equals(response.status, 'OK', 'this document keeps the worker alive');
  }

  popup.close();
  
  await new Promise(resolve => t.step_timeout(resolve, 1000));
  return request;
}
