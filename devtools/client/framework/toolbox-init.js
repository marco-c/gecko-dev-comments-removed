



"use strict";

const { require } = ChromeUtils.importESModule(
  "resource://devtools/shared/loader/Loader.sys.mjs"
);


const href = window.location.href.replace("about:", "http://");
const url = new window.URL(href);


let host = window.browsingContext.embedderElement;



if (!host) {
  host = {
    contentWindow: window,
    contentDocument: document,
    
    
    setAttribute() {},
    ownerDocument: document,
    
    
    
    addEventListener() {},
  };
}

const onLoad = new Promise(r => {
  host.contentWindow.addEventListener("DOMContentLoaded", r, { once: true });
});

async function showErrorPage(doc, errorMessage) {
  const win = doc.defaultView;
  const { BrowserLoader } = ChromeUtils.importESModule(
    "resource://devtools/shared/loader/browser-loader.sys.mjs"
  );
  const browserRequire = BrowserLoader({
    window: win,
    useOnlyShared: true,
  }).require;

  const React = browserRequire("devtools/client/shared/vendor/react");
  const ReactDOM = browserRequire("devtools/client/shared/vendor/react-dom");
  const DebugTargetErrorPage = React.createFactory(
    require("resource://devtools/client/framework/components/DebugTargetErrorPage.js")
  );
  const { LocalizationHelper } = browserRequire("devtools/shared/l10n");
  const L10N = new LocalizationHelper(
    "devtools/client/locales/toolbox.properties"
  );

  
  await onLoad;

  
  document.title = L10N.getStr("toolbox.debugTargetInfo.tabTitleError");

  const mountEl = doc.querySelector("#toolbox-init-mount");
  const element = DebugTargetErrorPage({
    errorMessage,
    L10N,
  });
  ReactDOM.render(element, mountEl);

  
  win.addEventListener(
    "unload",
    () => {
      ReactDOM.unmountComponentAtNode(mountEl);
    },
    { once: true }
  );
}








async function showOnboardingPage(doc) {
  const win = doc.defaultView;
  const { BrowserLoader } = ChromeUtils.importESModule(
    "resource://devtools/shared/loader/browser-loader.sys.mjs"
  );
  const browserRequire = BrowserLoader({
    window: win,
    useOnlyShared: true,
  }).require;

  const React = browserRequire("devtools/client/shared/vendor/react");
  const ReactDOM = browserRequire("devtools/client/shared/vendor/react-dom");
  const OnboardingPage = React.createFactory(
    require("resource://devtools/client/framework/components/OnboardingPage.js")
  );

  
  await onLoad;

  doc.l10n.addResourceIds(["devtools/client/toolbox.ftl"]);

  const mountEl = doc.querySelector("#toolbox-init-mount");
  const element = OnboardingPage({
    onAcceptButtonClick() {
      
      ReactDOM.unmountComponentAtNode(mountEl);
      
      initToolbox(url, host, true);
    },
  });
  ReactDOM.render(element, mountEl);

  
  win.addEventListener(
    "unload",
    () => {
      ReactDOM.unmountComponentAtNode(mountEl);
    },
    { once: true }
  );
}














async function initToolbox(url, host, bypassPrefCheck = false) {
  const {
    gDevTools,
  } = require("resource://devtools/client/framework/devtools.js");

  const {
    commandsFromURL,
  } = require("resource://devtools/client/framework/commands-from-url.js");
  const {
    Toolbox,
  } = require("resource://devtools/client/framework/toolbox.js");

  
  const tool = url.searchParams.get("tool");
  const type = url.searchParams.get("type");
  const remoteId = url.searchParams.get("remoteId");

  try {
    
    
    
    
    if (
      type === "process" &&
      !remoteId &&
      !Services.prefs.getBoolPref("devtools.chrome.enabled")
    ) {
      showErrorPage(
        host.contentDocument,
        `Can't open multiprocess browser toolbox without chrome.devtools.enabled pref set to true.`
      );
      return;
    }

    if (!type) {
      showErrorPage(host.contentDocument, `Missing a type argument`);
      return;
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    if (
      type != "worker" &&
      !remoteId &&
      !Services.prefs.getBoolPref("devtools.allow-about-toolbox-url", false) &&
      !(
        type == "tab" &&
        Services.prefs.getBoolPref(
          "devtools.aboutdebugging.local-tab-debugging",
          false
        )
      ) &&
      !(
        type == "process" &&
        Services.prefs.getBoolPref(
          "devtools.aboutdebugging.process-debugging",
          false
        )
      ) &&
      !bypassPrefCheck
    ) {
      showOnboardingPage(host.contentDocument);
      return;
    }

    const commands = await commandsFromURL(url);
    const toolbox = gDevTools.getToolboxForCommands(commands);
    if (toolbox && toolbox.isDestroying()) {
      
      
      await toolbox.destroy();
    }

    
    commands.descriptorFront.once("descriptor-destroyed", function () {
      
      if (host.contentDocument) {
        const error = new Error("Debug target was disconnected");
        showErrorPage(host.contentDocument, `${error}`);
      }
    });

    const options = { customIframe: host };
    await gDevTools.showToolbox(commands, {
      toolId: tool,
      hostType: Toolbox.HostType.PAGE,
      hostOptions: options,
    });
  } catch (error) {
    
    console.error("Exception while loading the toolbox", error);
    showErrorPage(host.contentDocument, `${error}`);
  }
}


if (url.search.length > 1) {
  initToolbox(url, host);
}


