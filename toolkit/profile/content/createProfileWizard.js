



const C = Cc;
const I = Ci;

const ToolkitProfileService = "@mozilla.org/toolkit/profile-service;1";

var gProfileService;

var gDefaultProfileParent;


var gProfileRoot;


var gProfileDisplay;


function initWizard() {
  try {
    gProfileService = C[ToolkitProfileService].getService(
      I.nsIToolkitProfileService
    );

    gDefaultProfileParent = Services.dirsvc.get("DefProfRt", I.nsIFile);

    
    gProfileDisplay = document.getElementById("profileDisplay").firstChild;
    document.addEventListener("wizardfinish", onFinish);
    document
      .getElementById("explanation")
      .addEventListener("pageshow", enableNextButton);
    document
      .getElementById("createProfile")
      .addEventListener("pageshow", initSecondWizardPage);
    setDisplayToDefaultFolder();
    document.getElementById("profileName").addEventListener("input", event => {
      updateProfileName(event.target.value);
    });
    document
      .getElementById("create-profile-choose-folder")
      .addEventListener("command", () => chooseProfileFolder());
    document.getElementById("useDefault").addEventListener("command", () => {
      setDisplayToDefaultFolder();
      updateProfileDisplay();
    });
  } catch (e) {
    window.close();
    throw e;
  }
}


function initSecondWizardPage() {
  document
    .getElementById("createProfileWizard")
    .removeAttribute("aria-describedby");

  var profileName = document.getElementById("profileName");
  profileName.select();
  profileName.focus();

  
  checkCurrentInput(profileName.value);
}

const kSaltTable = [
  "a",
  "b",
  "c",
  "d",
  "e",
  "f",
  "g",
  "h",
  "i",
  "j",
  "k",
  "l",
  "m",
  "n",
  "o",
  "p",
  "q",
  "r",
  "s",
  "t",
  "u",
  "v",
  "w",
  "x",
  "y",
  "z",
  "1",
  "2",
  "3",
  "4",
  "5",
  "6",
  "7",
  "8",
  "9",
  "0",
];

var kSaltString = "";
for (var i = 0; i < 8; ++i) {
  kSaltString += kSaltTable[Math.floor(Math.random() * kSaltTable.length)];
}

function saltName(aName) {
  return kSaltString + "." + aName;
}

function setDisplayToDefaultFolder() {
  var defaultProfileDir = gDefaultProfileParent.clone();
  defaultProfileDir.append(
    saltName(document.getElementById("profileName").value)
  );
  gProfileRoot = defaultProfileDir;
  document.getElementById("useDefault").disabled = true;
}

function updateProfileDisplay() {
  gProfileDisplay.data = gProfileRoot.path;
}


async function chooseProfileFolder() {
  var newProfileRoot;

  var dirChooser = C["@mozilla.org/filepicker;1"].createInstance(
    I.nsIFilePicker
  );
  dirChooser.init(
    window.browsingContext,
    await document.l10n.formatValue("create-profile-choose-folder-title"),
    I.nsIFilePicker.modeGetFolder
  );
  dirChooser.appendFilters(I.nsIFilePicker.filterAll);

  
  dirChooser.displayDirectory = gDefaultProfileParent;

  dirChooser.open(() => {
    newProfileRoot = dirChooser.file;

    
    
    document.getElementById("useDefault").disabled =
      newProfileRoot.parent.equals(gDefaultProfileParent);

    gProfileRoot = newProfileRoot;
    updateProfileDisplay();
  });
}


function checkCurrentInput(currentInput) {
  let wizard = document.querySelector("wizard");
  var finishButton = wizard.getButton("finish");
  var finishText = document.getElementById("finishText");
  var canAdvance;

  var error = checkProfileName(currentInput);

  if (!error) {
    finishText.className = "";
    document.l10n.setAttributes(finishText, "create-profile-finish-text");
    canAdvance = true;
  } else {
    finishText.className = "error";
    document.l10n.setAttributes(finishText, error.id, error.args);
    canAdvance = false;
  }

  wizard.canAdvance = canAdvance;
  finishButton.disabled = !canAdvance;

  updateProfileDisplay();

  return canAdvance;
}

function updateProfileName(aNewName) {
  if (checkCurrentInput(aNewName)) {
    gProfileRoot.leafName = saltName(aNewName);
    updateProfileDisplay();
  }
}




function checkProfileName(profileNameToCheck) {
  
  if (!/\S/.test(profileNameToCheck)) {
    return { id: "create-profile-name-empty" };
  }

  
  if (/([\\*:?<>|\/\"])/.test(profileNameToCheck)) {
    return {
      id: "create-profile-name-invalid-character",
      args: { character: RegExp.$1 },
    };
  }

  
  if (profileExists(profileNameToCheck)) {
    return { id: "create-profile-name-exists" };
  }

  
  return null;
}

function profileExists(aName) {
  for (let profile of gProfileService.profiles) {
    if (profile.name.toLowerCase() == aName.toLowerCase()) {
      return true;
    }
  }

  return false;
}


function enableNextButton() {
  document.querySelector("wizard").canAdvance = true;
}

function onFinish(event) {
  var profileName = document.getElementById("profileName").value;
  var profile;
  let source = window.arguments[2];

  
  try {
    profile = gProfileService.createProfile(gProfileRoot, profileName, source);
  } catch (e) {
    event.preventDefault();
    showProfileCreationFailed(e);
    return;
  }

  if (window.arguments && window.arguments[1]) {
    
    window.arguments[1].CreateProfile(profile);
  } else {
    
    var profileLock = profile.lock(null);

    var dialogParams = window.arguments[0].QueryInterface(
      I.nsIDialogParamBlock
    );
    dialogParams.objects.insertElementAt(profileLock, 0);
  }
}

async function showProfileCreationFailed(error) {
  let [title, message] = await document.l10n.formatValues([
    { id: "create-profile-creation-failed-title" },
    { id: "create-profile-creation-failed-message" },
  ]);
  Services.prompt.alert(window, title, message + "\n" + error);
}

window.addEventListener("load", initWizard);
