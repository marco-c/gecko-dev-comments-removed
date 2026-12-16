








const kType = 'video/mp4; codecs="avc1.4D401E"';
const kTimescale = 15360;
const kFrameTicks = 512;

async function openMediaSource() {
  const ms = new MediaSource();
  const video = document.createElement("video");
  video.preload = "auto";
  video.src = URL.createObjectURL(ms);
  document.body.appendChild(video);
  SimpleTest.registerCleanupFunction(() => {
    video.remove();
    video.removeAttribute("src");
    video.load();
  });
  await once(ms, "sourceopen");
  return { ms, video, sb: ms.addSourceBuffer(kType) };
}

async function openVideo(file) {
  const video = document.createElement("video");
  video.preload = "auto";
  video.src = `${file}?src`;
  document.body.appendChild(video);
  SimpleTest.registerCleanupFunction(() => {
    video.remove();
    video.removeAttribute("src");
    video.load();
  });
  await once(video, "loadeddata");
  return video;
}

async function appendFragments(file) {
  const result = await openMediaSource();
  for (const segment of splitIntoFragments(await fetchWithXHR(file))) {
    await loadSegment(result.sb, segment);
  }
  return result;
}




async function checkFrames(
  video,
  aCount,
  name,
  aColorOf = index => kFrameColors[index % 3]
) {
  const buffered = video.buffered;
  if (buffered.length != 1) {
    
    const ranges = timeRangeToString(buffered);
    ok(false, `${name}: one range expected, got ${ranges}`);
    return;
  }
  const start = buffered.start(0);
  for (let i = 0; i < aCount; i++) {
    const time = start + (i * kFrameTicks + kFrameTicks / 2) / kTimescale;
    const color = await colorAt(video, time);
    isColor(color, aColorOf(i), `${name}: frame ${i}`);
  }
}

add_setup(async function () {
  await SpecialPowers.pushPrefEnv({
    set: [
      ...gMSETestPrefs,
      ["media.mp4.frame-ends-across-fragments.enabled", true],
    ],
  });
});
