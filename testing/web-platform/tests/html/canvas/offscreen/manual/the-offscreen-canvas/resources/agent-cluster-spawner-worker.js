

onmessage = e => {
  if (typeof Worker === "undefined") {
    postMessage("Worker is not exposed in DedicatedWorkerGlobalScope");
    return;
  }
  const worker = new Worker("agent-cluster-receiver-port.js");
  worker.onmessage = workerEvent => postMessage(workerEvent.data);
  worker.postMessage(null, [e.ports[0]]);
};
