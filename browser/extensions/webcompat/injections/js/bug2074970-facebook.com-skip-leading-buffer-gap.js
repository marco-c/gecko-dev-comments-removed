



"use strict";













const MAX_LEADING_GAP_SECONDS = 1;


const SEEK_PAST_EDGE_SECONDS = 0.001;

function skipLeadingBufferGap({ target }) {
  if (!(target instanceof HTMLMediaElement) || target.paused) {
    return;
  }
  const { buffered, currentTime } = target;
  if (!buffered.length) {
    return;
  }
  const start = buffered.start(0);
  if (currentTime < start && start - currentTime <= MAX_LEADING_GAP_SECONDS) {
    console.info(
      "Media currentTime has been altered for compatibility reasons. See https://bugzilla.mozilla.org/show_bug.cgi?id=2074970 for details."
    );
    target.currentTime = Math.min(
      start + SEEK_PAST_EDGE_SECONDS,
      buffered.end(0)
    );
  }
}

for (const type of ["canplay", "playing"]) {
  document.addEventListener(type, skipLeadingBufferGap, true);
}
