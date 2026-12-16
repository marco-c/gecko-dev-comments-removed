










(function () {
  const tokenData = document.getElementById("token_data");
  if (!tokenData) {
    return;
  }
  const port = browser.runtime.connectNative("mozacEnterpriseSso");
  port.postMessage({ type: "token_data", data: tokenData.textContent });
})();
