









add_setup(async function () {
  const root = await IOUtils.createUniqueDirectory(
    PathUtils.tempDir,
    "gio-extension-type"
  );
  registerCleanupFunction(() => IOUtils.remove(root, { recursive: true }));

  
  
  const type = "application/x-extension-shtml";
  await IOUtils.makeDirectory(PathUtils.join(root, "mime"));
  await IOUtils.writeUTF8(
    PathUtils.join(root, "mime", "globs2"),
    `50:${type}:*.shtml\n`
  );
  await IOUtils.makeDirectory(PathUtils.join(root, "applications"));
  await IOUtils.writeUTF8(
    PathUtils.join(root, "applications", "test-app.desktop"),
    "[Desktop Entry]\nType=Application\nName=Test App\nExec=true %u\n" +
      `MimeType=${type};\n`
  );
  await IOUtils.writeUTF8(
    PathUtils.join(root, "mimeapps.list"),
    `[Default Applications]\n${type}=test-app.desktop\n`
  );
  Services.env.set("XDG_CONFIG_HOME", root);
  Services.env.set("XDG_CONFIG_DIRS", root);
  Services.env.set("XDG_DATA_HOME", root);
  Services.env.set("XDG_DATA_DIRS", root);
});

add_task(function test_gio_sees_made_up_type() {
  const gio = Cc["@mozilla.org/gio-service;1"].getService(Ci.nsIGIOService);
  Assert.equal(
    gio.getMimeTypeFromExtension("shtml"),
    "application/x-extension-shtml",
    "GLib gives the made-up type for .shtml"
  );
  Assert.ok(
    gio.getAppForMimeType("application/x-extension-shtml"),
    "The made-up type has a default app"
  );
});

add_task(function test_shtml_is_html() {
  const mimeService = Cc["@mozilla.org/mime;1"].getService(Ci.nsIMIMEService);
  Assert.equal(mimeService.getTypeFromExtension("shtml"), "text/html");
  Assert.equal(mimeService.getTypeFromExtension("SHTML"), "text/html");
});
