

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
