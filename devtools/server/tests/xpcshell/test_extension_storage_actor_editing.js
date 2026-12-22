


"use strict";

const { ExtensionTestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/ExtensionXPCShellUtils.sys.mjs"
);

const { TestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/TestUtils.sys.mjs"
);

const {
  createMissingIndexedDBDirs,
  extensionScriptWithMessageListener,
  getExtensionConfig,
  openAddonStoragePanel,
  shutdown,
  startupExtension,
} = require("resource://test/webextension-helpers.js");
const {
  SEPARATOR_GUID,
} = require("resource://devtools/server/actors/resources/storage/index.js");

const l10n = new Localization(["devtools/client/storage.ftl"], true);
const sessionString = l10n.formatValueSync("storage-expires-session");
const getExtensionStorageUniqueKey = (area, name) =>
  name + SEPARATOR_GUID + area;


const { PromiseTestUtils } = ChromeUtils.importESModule(
  "resource://testing-common/PromiseTestUtils.sys.mjs"
);
PromiseTestUtils.allowMatchingRejectionsGlobally(
  /Message manager disconnected/
);

const { createAppInfo, promiseStartupManager } = AddonTestUtils;

AddonTestUtils.init(this);
createAppInfo("xpcshell@tests.mozilla.org", "XPCShell", "1", "42");

ExtensionTestUtils.init(this);

add_setup(async function setup() {
  await promiseStartupManager();
  const dir = createMissingIndexedDBDirs();

  Assert.ok(
    dir.exists(),
    "Should have a 'storage/permanent' dir in the profile dir"
  );
});












add_task(
  async function test_editing_items_in_panel_parses_supported_values_correctly() {
    const extension = await startupExtension(
      getExtensionConfig({ background: extensionScriptWithMessageListener })
    );

    const host = await extension.awaitMessage("extension-origin");

    const { commands, extensionStorage } = await openAddonStoragePanel(
      extension.id
    );

    const oldItem = { a: 123 };
    const key = Object.keys(oldItem)[0];
    const oldValue = oldItem[key];
    
    
    
    
    
    
    const valueInfo = [
      [true, "true", "true"],
      ["hi", "hi", "hi"],
      [456, "456", "456"],
      [{ b: 789 }, "{b: 789}", '{"b":789}'],
      [[1, 2, 3], "[1, 2, 3]", "[1,2,3]"],
      [null, "null", "null"],
    ];
    for (const [value, editItemValueStr, toStoreObjectValueStr] of valueInfo) {
      info("Setting a storage item through the extension");
      extension.sendMessage("storage-local-fireOnChanged");
      extension.sendMessage("storage-local-set", oldItem);
      await extension.awaitMessage("storage-local-set:done");
      await extension.awaitMessage("storage-local-onChanged");

      info(
        "Editing the storage item in the panel with a new value of a different type"
      );
      
      
      await extensionStorage.editItem({
        host,
        field: "value",
        items: {
          uniqueKey: getExtensionStorageUniqueKey("local", key),
          name: key,
          value: editItemValueStr,
        },
        oldValue,
      });

      info(
        "Verifying item in the storage actor matches the item edited in the panel"
      );
      const { data } = await extensionStorage.getStoreObjects(host);
      Assert.deepEqual(
        data,
        [
          {
            uniqueKey: getExtensionStorageUniqueKey("local", key),
            area: "local",
            name: key,
            value: { str: toStoreObjectValueStr },
            isValueEditable: true,
          },
        ],
        "Got the expected results on populated storage.local"
      );

      
      
      
      info(
        "Verifying the expected new value matches the value fetched in the extension"
      );
      extension.sendMessage("storage-local-get", key);
      const extItem = await extension.awaitMessage("storage-local-get:done");
      Assert.deepEqual(
        value,
        extItem[key],
        `The string value ${editItemValueStr} was correctly parsed to ${value}`
      );
    }

    await shutdown(extension, commands);
  }
);











add_task(
  async function test_modifying_items_in_panel_updates_extension_storage_local_data() {
    const extension = await startupExtension(
      getExtensionConfig({ background: extensionScriptWithMessageListener })
    );

    const host = await extension.awaitMessage("extension-origin");

    const { commands, extensionStorage } = await openAddonStoragePanel(
      extension.id
    );

    const DEFAULT_VALUE = "value"; 
    let items = {
      guid_1: DEFAULT_VALUE,
      guid_2: DEFAULT_VALUE,
      guid_3: DEFAULT_VALUE,
    };

    info("Adding storage items from the extension");
    let storesUpdate = extensionStorage.once("single-store-update");
    extension.sendMessage("storage-local-set", items);
    await extension.awaitMessage("storage-local-set:done");

    info("Waiting for the storage actor to emit a 'stores-update' event");
    let data = await storesUpdate;
    Assert.deepEqual(
      {
        added: {
          extensionStorage: {
            [host]: [
              getExtensionStorageUniqueKey("local", "guid_1"),
              getExtensionStorageUniqueKey("local", "guid_2"),
              getExtensionStorageUniqueKey("local", "guid_3"),
            ],
          },
        },
        changed: undefined,
        deleted: undefined,
      },
      data,
      "The change data from the storage actor's 'stores-update' event matches the changes made in the client."
    );

    info("Waiting for panel to edit some items");
    storesUpdate = extensionStorage.once("single-store-update");
    await extensionStorage.editItem({
      host,
      field: "value",
      items: {
        uniqueKey: getExtensionStorageUniqueKey("local", "guid_1"),
        name: "guid_1",
        value: "anotherValue",
      },
      DEFAULT_VALUE,
    });

    info("Waiting for the storage actor to emit a 'stores-update' event");
    data = await storesUpdate;
    Assert.deepEqual(
      {
        added: undefined,
        changed: {
          extensionStorage: {
            [host]: [getExtensionStorageUniqueKey("local", "guid_1")],
          },
        },
        deleted: undefined,
      },
      data,
      "The change data from the storage actor's 'stores-update' event matches the changes made in the client."
    );

    items = {
      guid_1: "anotherValue",
      guid_2: DEFAULT_VALUE,
      guid_3: DEFAULT_VALUE,
    };
    extension.sendMessage("storage-local-get", Object.keys(items));
    let extItems = await extension.awaitMessage("storage-local-get:done");
    Assert.deepEqual(
      items,
      extItems,
      `The storage items in the extension match the items in the panel`
    );

    info("Waiting for panel to remove an item");
    storesUpdate = extensionStorage.once("single-store-update");
    await extensionStorage.removeItem(
      host,
      getExtensionStorageUniqueKey("local", "guid_3")
    );

    info("Waiting for the storage actor to emit a 'stores-update' event");
    data = await storesUpdate;
    Assert.deepEqual(
      {
        added: undefined,
        changed: undefined,
        deleted: {
          extensionStorage: {
            [host]: [getExtensionStorageUniqueKey("local", "guid_3")],
          },
        },
      },
      data,
      "The change data from the storage actor's 'stores-update' event matches the changes made in the client."
    );

    items = {
      guid_1: "anotherValue",
      guid_2: DEFAULT_VALUE,
    };
    extension.sendMessage("storage-local-get", Object.keys(items));
    extItems = await extension.awaitMessage("storage-local-get:done");
    Assert.deepEqual(
      items,
      extItems,
      `The storage items in the extension match the items in the panel`
    );

    info("Waiting for panel to remove all items");
    const storesCleared = extensionStorage.once("single-store-cleared");
    await extensionStorage.removeAll(host);

    info("Waiting for the storage actor to emit a 'stores-cleared' event");
    data = await storesCleared;
    Assert.deepEqual(
      {
        clearedHostsOrPaths: {
          [host]: [],
        },
      },
      data,
      "The change data from the storage actor's 'stores-cleared' event matches the changes made in the client."
    );

    items = {};
    extension.sendMessage("storage-local-get", Object.keys(items));
    extItems = await extension.awaitMessage("storage-local-get:done");
    Assert.deepEqual(
      items,
      extItems,
      `The storage items in the extension match the items in the panel`
    );

    await shutdown(extension, commands);
  }
);

add_task(
  async function test_modifying_items_in_panel_updates_extension_storage_sync_data() {
    const extension = await startupExtension(
      getExtensionConfig({
        background: extensionScriptWithMessageListener,
        
        manifest: {
          browser_specific_settings: {
            gecko: { id: "panel-updates-extension-storage-sync@xpcshell" },
          },
        },
      })
    );

    const host = await extension.awaitMessage("extension-origin");
    const { commands, extensionStorage } = await openAddonStoragePanel(
      extension.id
    );

    extension.sendMessage("storage-sync-set", {
      guid_1: "value",
      guid_2: "value",
      guid_3: "value",
    });
    await extension.awaitMessage("storage-sync-set:done");
    await TestUtils.waitForCondition(async () => {
      const { data } = await extensionStorage.getStoreObjects(host, null, {
        sessionString,
      });
      return data.length === 3;
    }, "Wait for storage.sync items to appear in the panel");

    await extensionStorage.editItem({
      host,
      field: "value",
      items: {
        uniqueKey: getExtensionStorageUniqueKey("sync", "guid_1"),
        name: "guid_1",
        value: "anotherValue",
      },
    });
    extension.sendMessage("storage-sync-get", null);
    Assert.deepEqual(
      await extension.awaitMessage("storage-sync-get:done"),
      {
        guid_1: "anotherValue",
        guid_2: "value",
        guid_3: "value",
      },
      "The edited storage.sync item matches the item in the panel"
    );

    await extensionStorage.removeItem(
      host,
      getExtensionStorageUniqueKey("sync", "guid_3")
    );
    extension.sendMessage("storage-sync-get", null);
    Assert.deepEqual(
      await extension.awaitMessage("storage-sync-get:done"),
      {
        guid_1: "anotherValue",
        guid_2: "value",
      },
      "The removed storage.sync item was removed from the extension"
    );

    await extensionStorage.removeAll(host);
    extension.sendMessage("storage-sync-get", null);
    Assert.deepEqual(
      await extension.awaitMessage("storage-sync-get:done"),
      {},
      "The storage.sync items were removed from the extension"
    );

    await shutdown(extension, commands);
  }
);
