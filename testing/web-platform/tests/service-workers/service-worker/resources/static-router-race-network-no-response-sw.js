self.addEventListener("install", event => {
  event.waitUntil(event.addRoutes({
    condition: { requestMode: "no-cors" },
    source: "race-network-and-fetch-handler"
  }));
  self.skipWaiting();
});

self.addEventListener("activate", event => event.waitUntil(clients.claim()));




self.addEventListener("fetch", event => {
  const url = new URL(event.request.url);
  if (url.searchParams.has("sw_slow")) {
    const start = Date.now();
    while (Date.now() - start < 200) { }
  }
  if (url.searchParams.has("respond"))
    event.respondWith(new Response("unused"));
});
