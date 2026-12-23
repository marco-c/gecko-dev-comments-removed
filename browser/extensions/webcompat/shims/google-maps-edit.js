



"use strict";












const STORAGE_ACCESS_ORIGIN = "https://www.google.com";
const EDIT_FRAME_URL_PREFIX = `${STORAGE_ACCESS_ORIGIN}/local/place/rap/`;

const seenFrames = new WeakSet();

async function requestAccessAndReload(iframe) {
  console.warn(
    `When editing places in Google Maps, Firefox calls the Storage Access API on behalf of the site. See https://bugzilla.mozilla.org/show_bug.cgi?id=1930133 for details.`
  );

  try {
    await document.requestStorageAccessForOrigin(STORAGE_ACCESS_ORIGIN);
  } catch {
    return;
  }

  
  observer.disconnect();

  
  iframe.src = iframe.src;
}



const observer = new MutationObserver(() => {
  for (const iframe of document.getElementsByTagName("iframe")) {
    if (
      !seenFrames.has(iframe) &&
      iframe.src.startsWith(EDIT_FRAME_URL_PREFIX)
    ) {
      seenFrames.add(iframe);
      requestAccessAndReload(iframe);
    }
  }
});
observer.observe(document, { childList: true, subtree: true });
