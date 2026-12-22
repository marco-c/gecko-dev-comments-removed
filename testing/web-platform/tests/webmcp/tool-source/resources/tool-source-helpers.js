

const kToolsFramePath = '/webmcp/tool-source/resources/tools-frame.html';



function toolsFrameUrl(origin = self.origin, tools = [], exposedTo = []) {
  const params = new URLSearchParams();
  params.set('tools', tools.join(','));
  for (const exposed of exposedTo) {
    params.append('exposedTo', exposed);
  }
  return `${origin}${kToolsFramePath}?${params}`;
}




function toolsFrameReady(getWin) {
  return new Promise(resolve => {
    window.addEventListener('message', function listener(e) {
      if (e.source === getWin() && e.data?.action === 'toolsFrameReady') {
        window.removeEventListener('message', listener);
        resolve();
      }
    });
  });
}




async function addFrame(t, url) {
  const iframe = document.createElement('iframe');
  iframe.allow = 'tools *';
  iframe.src = url;
  const ready = toolsFrameReady(() => iframe.contentWindow);
  document.body.appendChild(iframe);
  t.add_cleanup(() => iframe.remove());
  await ready;
  return iframe;
}



async function navigateFrame(iframe, url) {
  const ready = toolsFrameReady(() => iframe.contentWindow);
  iframe.src = url;
  await ready;
}



async function openPopup(t, url) {
  let popup;
  const ready = toolsFrameReady(() => popup);
  popup = window.open(url);
  t.add_cleanup(() => popup.close());
  await ready;
  return popup;
}

let nextCommandId = 0;



function sendCommand(win, command) {
  const id = nextCommandId++;
  return new Promise((resolve, reject) => {
    const listener = e => {
      if (e.data?.id !== id) {
        return;
      }
      window.removeEventListener('message', listener);
      if (e.data.error) {
        reject(new Error(e.data.error));
      } else {
        resolve(e.data.result);
      }
    };
    window.addEventListener('message', listener);
    win.postMessage({...command, id}, '*');
  });
}



function nextToolEvent(win, type) {
  return new Promise(resolve => {
    window.addEventListener('message', function listener(e) {
      if (e.source === win && e.data?.action === 'toolEvent' &&
          e.data.type === type) {
        window.removeEventListener('message', listener);
        resolve(e.data);
      }
    });
  });
}
