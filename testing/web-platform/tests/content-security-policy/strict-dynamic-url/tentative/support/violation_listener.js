



window.addEventListener('securitypolicyviolation', e => {
  top.postMessage(`CSP_VIOLATION ${e.effectiveDirective} ${e.blockedURI}`,
                  '*');
});
