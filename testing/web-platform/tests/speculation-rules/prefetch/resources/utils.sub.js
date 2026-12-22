




const SR_PREFETCH_UTILS_URL = new URL(document.currentScript.src, document.baseURI);








const CROSS_ORIGIN_HOST_THAT_WORKS_WITH_ACIWCO = "{{hosts[alt][]}}";

class PrefetchAgent extends RemoteContext {
  constructor(uuid, t) {
    super(uuid);
    this.t = t;
  }

  getExecutorURL(options = {}) {
    let {hostname, username, password, protocol, executor, ...extra} = options;
    let params = new URLSearchParams({uuid: this.context_id, ...extra});
    if(executor === undefined) {
      executor = "executor.sub.html";
    }
    let url = new URL(`${executor}?${params}`, SR_PREFETCH_UTILS_URL);
    if(hostname !== undefined) {
      url.hostname = hostname;
    }
    if(username !== undefined) {
      url.username = username;
    }
    if(password !== undefined) {
      url.password = password;
    }
    if(protocol !== undefined) {
      url.protocol = protocol;
      url.port = protocol === "https" ? "{{ports[https][0]}}" : "{{ports[http][0]}}";
    }
    return url;
  }

  
  
  
  
  
  async forceSinglePrefetch(url, extra = {}, wait_for_completion = true) {
    return this.forceSpeculationRules(
      {
        prefetch: [{source: 'list', urls: [url], ...extra}]
      }, wait_for_completion);
  }

  async forceSpeculationRules(rules, wait_for_completion = true) {
    await this.execute_script((rules) => {
      insertSpeculationRules(rules);
    }, [rules]);
    if (!wait_for_completion) {
      return Promise.resolve();
    }
    return new Promise(resolve => this.t.step_timeout(resolve, 2000));
  }

  
  
  
  
  
  async forceSinglePrefetchAndWaitForStatus(
      url, extra = {}, targetStatus = PRELOADING_STATUS.READY) {
    return this.forceSpeculationRulesAndWaitForStatus(
        {prefetch: [{source: 'list', urls: [url], ...extra}]}, url,
        targetStatus);
  }

  
  
  
  
  
  
  async forceSpeculationRulesAndWaitForStatus(
      rules, awaitedUrl, targetStatus = PRELOADING_STATUS.READY) {
    return this.executeScriptAndWaitForPrefetchStatus(
        awaitedUrl, rules => insertSpeculationRules(rules), [rules],
        targetStatus);
  }

  
  
  
  async executeScriptAndWaitForPrefetchStatus(
      url, fn, args = [], targetStatus = PRELOADING_STATUS.READY) {
    const unsubscribe = await subscribePrefetchStatusUpdated();
    if (unsubscribe === null) {
      await this.execute_script(fn, args);
      return new Promise(resolve => this.t.step_timeout(resolve, 2000));
    }
    const controller = new AbortController();
    let triggerTimeoutId;
    try {
      const triggerPromise =
          Promise
              .race([
                Promise.resolve().then(() => this.execute_script(fn, args)),
                new Promise((resolve, reject) => {
                  triggerTimeoutId = this.t.step_timeout(() => {
                    reject(new Error(
                        'Timed out waiting for prefetch trigger response'));
                  }, PREFETCH_TRIGGER_TIMEOUT_MS);
                }),
              ])
              .finally(() => clearTimeout(triggerTimeoutId));
      const statusReached = waitForPrefetchStatus(
          this.t, url, targetStatus, controller.signal, triggerPromise);
      const [event] = await Promise.all([
        statusReached,
        triggerPromise,
      ]);
      return event;
    } finally {
      clearTimeout(triggerTimeoutId);
      controller.abort();
      await unsubscribe();
    }
  }

  
  
  
  
  
  async navigate(url, {expectedDestinationUrl} = {}) {
    await this.execute_script((url) => {
      window.executor.suspend(() => {
        location.href = url;
      });
    }, [url]);
    if (expectedDestinationUrl === undefined) {
      expectedDestinationUrl = url;
    }
    if (expectedDestinationUrl) {
      expectedDestinationUrl.username = '';
      expectedDestinationUrl.password = '';
      assert_equals(
          await this.execute_script(() => location.href),
          expectedDestinationUrl.toString(),
          "expected navigation to reach destination URL");
    }
    await this.execute_script(() => {});
  }

  async getRequestHeaders() {
    return this.execute_script(() => requestHeaders);
  }

  async getResponseCookies() {
    return this.execute_script(() => {
      let cookie = {};
      document.cookie.split(/\s*;\s*/).forEach((kv)=>{
        let [key, value] = kv.split(/\s*=\s*/);
        cookie[key] = value;
      });
      return cookie;
    });
  }

  async getRequestCookies() {
    return this.execute_script(() => window.requestCookies);
  }

  async getRequestCredentials() {
    return this.execute_script(() => window.requestCredentials);
  }

  async setReferrerPolicy(referrerPolicy) {
    return this.execute_script(referrerPolicy => {
      const meta = document.createElement("meta");
      meta.name = "referrer";
      meta.content = referrerPolicy;
      document.head.append(meta);
    }, [referrerPolicy]);
  }

  async getDeliveryType(){
    return this.execute_script(() => {
      return performance.getEntriesByType("navigation")[0].deliveryType;
    });
  }
}




function getPrefetchUrl(extra_params={}) {
  let params = new URLSearchParams({ uuid: token(), ...extra_params });
  return new URL(`prefetch.py?${params}`, SR_PREFETCH_UTILS_URL);
}


function getPrefetchUrlList(n) {
  return Array.from({ length: n }, () => getPrefetchUrl());
}

async function isUrlPrefetched(url) {
  let response = await fetch(url, {redirect: 'follow'});
  assert_true(response.ok);
  return response.json();
}





async function waitUntilPrefetched(t, url, deadline_ms) {
  let timedOut = false;
  const timerId = t.step_timeout(() => {
    timedOut = true;
  }, deadline_ms);
  try {
    while (true) {
      const count = await isUrlPrefetched(url);
      if (count > 0 || timedOut) {
        return count;
      }
      await new Promise(resolve => t.step_timeout(resolve, 100));
    }
  } finally {
    clearTimeout(timerId);
  }
}


async function spawnWindowWithReference(t, options = {}, uuid = token()) {
  let agent = new PrefetchAgent(uuid, t);
  let w = window.open(agent.getExecutorURL(options), '_blank', options);
  t.add_cleanup(() => w.close());
  return {"agent":agent, "window":w};
}


async function spawnWindow(t, options = {}, uuid = token()) {
  let agent_window_pair = await spawnWindowWithReference(t, options, uuid);
  return agent_window_pair.agent;
}





async function clearCookiesAtOrigin(url, cookies) {
  const destination = new URL(url, location.href);
  const agent = new RemoteContext(token());
  const cleanupUrl = remoteExecutorUrl(agent.context_id, {
    host: destination.host,
    protocol: destination.protocol,
  });
  const cleanupWindow = window.open();
  assert_not_equals(cleanupWindow, null, 'Cookie cleanup window must open');
  let timeoutId;
  try {
    
    cleanupWindow.location = cleanupUrl;
    await Promise.race([
      agent.execute_script(
          cookies => {
            for (const {name, path} of cookies) {
              document.cookie = `${name}=; path=${path}; max-age=0`;
            }
          },
          [cookies]),
      new Promise((resolve, reject) => {
        
        timeoutId = step_timeout(() => {
          reject(new Error(
              `Timed out clearing cookies for ${destination.origin}`));
        }, 10000);
      }),
    ]);
  } finally {
    clearTimeout(timeoutId);
    cleanupWindow.close();
  }
}

function insertSpeculationRules(body) {
  let script = document.createElement('script');
  script.type = 'speculationrules';
  script.textContent = JSON.stringify(body);
  document.head.appendChild(script);
}


























const PRELOADING_STATUS = {
  READY: 'ready',
  FAILURE: 'failure',
};



const PREFETCH_TRIGGER_TIMEOUT_MS = 10000;
const PREFETCH_STATUS_UPDATE_TIMEOUT_MS = 2000;








async function subscribePrefetchStatusUpdated() {
  try {
    return await test_driver.bidi.speculation.prefetch_status_updated.subscribe(
        {contexts: null});
  } catch (error) {
    if (error === 'error: Action bidi.session.subscribe not implemented') {
      return null;
    }
    throw error;
  }
}





















function waitForPrefetchStatus(t, url, targetStatus = PRELOADING_STATUS.READY,
                               signal = t.get_signal(), triggerPromise = null) {
  const targetHref = url == null ? null : new URL(url, location.href).href;
  return new Promise((resolve, reject) => {
    let removeHandler = () => {};
    let timeoutId;
    let settled = false;
    const cleanup = () => {
      settled = true;
      clearTimeout(timeoutId);
      removeHandler();
      signal.removeEventListener('abort', onAbort);
      t.get_signal().removeEventListener('abort', onAbort);
    };
    const onAbort = () => {
      cleanup();
      reject(new DOMException('Prefetch status wait aborted', 'AbortError'));
    };
    if (signal.aborted || t.get_signal().aborted) {
      onAbort();
      return;
    }
    signal.addEventListener('abort', onAbort, {once: true});
    t.get_signal().addEventListener('abort', onAbort, {once: true});
    const startTimeout = () => {
      if (settled) {
        return;
      }
      timeoutId = t.step_timeout(() => {
        cleanup();
        reject(new Error(
            `Timed out waiting for prefetch status '${targetStatus}' for ` +
            `${targetHref ?? 'any URL'}`));
      }, PREFETCH_STATUS_UPDATE_TIMEOUT_MS);
    };
    removeHandler =
        test_driver.bidi.speculation.prefetch_status_updated.on(event => {
          if (targetHref !== null && event.url !== targetHref) {
            return;
          }
          if (event.status === targetStatus) {
            cleanup();
            resolve(event);
          } else if (event.status === PRELOADING_STATUS.FAILURE &&
                     targetStatus !== PRELOADING_STATUS.FAILURE) {
            cleanup();
            reject(new Error(
                `Prefetch for ${event.url} reported 'failure' while waiting ` +
                `for '${targetStatus}'.`));
          }
        });
    if (triggerPromise === null) {
      startTimeout();
    } else {
      triggerPromise.then(startTimeout, error => {
        cleanup();
        reject(error);
      });
    }
  });
}



function addLink(href, insertion_point=document.body) {
  const a = document.createElement('a');
  a.href = href;
  insertion_point.appendChild(a);
  return a;
}




function insertDocumentRule(predicate, extra_options={}) {
  insertSpeculationRules({
    prefetch: [{
      source: 'document',
      eagerness: 'immediate',
      where: predicate,
      ...extra_options
    }]
  });
}

function assert_prefetched (requestHeaders, description) {
  assert_equals(requestHeaders.purpose, undefined,
    "The vendor-specific header Purpose has been deprecated.");
  assert_in_array(requestHeaders['sec-purpose'],
                  ["prefetch", "prefetch;anonymous-client-ip"], description);
}

function assert_prefetched_anonymous_client_ip(requestHeaders, description) {
  assert_equals(requestHeaders.purpose, undefined,
    "The vendor-specific header Purpose has been deprecated.");
  assert_equals(requestHeaders['sec-purpose'],
                "prefetch;anonymous-client-ip",
                description);
}

function assert_not_prefetched (requestHeaders, description){
  assert_equals(requestHeaders.purpose, undefined, description);
  assert_equals(requestHeaders['sec-purpose'], undefined, description);
}








function assert_prefetched_without_sec_purpose(requestHeaders, description) {
  assert_equals(requestHeaders.purpose, undefined,
    "The vendor-specific header Purpose has been deprecated.");
  assert_equals(requestHeaders['sec-purpose'], undefined, description);
}






function assert_intercept_prefetch(interceptedRequest, expectedUrl) {
  assert_equals(interceptedRequest.request.url, expectedUrl.toString(),
      "intercepted request URL.");

  assert_prefetched(interceptedRequest.request.headers,
      "Prefetch request should be intercepted.");

  if (new URL(location.href).searchParams.has('clientId')) {
    
    
    assert_equals(interceptedRequest.resultingClientId, "",
        "resultingClientId shouldn't be exposed.");

    
    
    assert_false(interceptedRequest.clientId === "",
        "clientId should be initiator.");
  }
}


function assert_intercept_non_prefetch(interceptedRequest, expectedUrl) {
  assert_equals(interceptedRequest.request.url, expectedUrl.toString(),
      "intercepted request URL.");

  assert_not_prefetched(interceptedRequest.request.headers,
      "Non-prefetch request should be intercepted.");

  if (new URL(location.href).searchParams.has('clientId')) {
    
    
    assert_not_equals(interceptedRequest.resultingClientId, "",
        "resultingClientId can be exposed.");

    assert_not_equals(interceptedRequest.clientId, "",
        "clientId should be initiator.");
  }
}

function assert_served_by_navigation_preload(requestHeaders) {
  assert_equals(
    requestHeaders['service-worker-navigation-preload'],
    'true',
    'Service-Worker-Navigation-Preload');
}



function addNoVarySearchHeaderUsingQueryParam(url, value){
  if(value){
    url.searchParams.append("nvs_header", value);
  }
}
