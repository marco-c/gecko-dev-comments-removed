



"use strict";










{
  console.info(
    "JSON.parse has been altered for compatibility reasons. See https://bugzil.la/2090027 for details."
  );

  const { parse } = JSON;
  const fixMimeType = (_, value) => {
    if (value?.mimeType === "video/mp4" && /\.m3u8($|\?)/.test(value.url)) {
      value.mimeType = "application/vnd.apple.mpegurl";
    }
    return value;
  };
  JSON.parse = function (text, reviver) {
    if (!reviver && typeof text == "string" && text.includes(".m3u8")) {
      return parse(text, fixMimeType);
    }
    return parse(text, reviver);
  };
}
