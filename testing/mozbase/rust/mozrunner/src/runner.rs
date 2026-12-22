



use mozprofile::prefreader::PrefReaderError;
use mozprofile::profile::Profile;
use std::collections::HashMap;
use std::env;
use std::ffi::{OsStr, OsString};
use std::fs;
use std::io;
use std::path::{Path, PathBuf};
use std::process;
use std::process::{Child, Command, Stdio};
use std::thread;
use std::time;
use tempfile::{Builder, TempDir};
use thiserror::Error;

use crate::firefox_args::Arg;

pub trait Runner {
    type Process;

    fn arg<S>(&mut self, arg: S) -> &mut Self
    where
        S: AsRef<OsStr>;

    fn args<I, S>(&mut self, args: I) -> &mut Self
    where
        I: IntoIterator<Item = S>,
        S: AsRef<OsStr>;

    fn env<K, V>(&mut self, key: K, value: V) -> &mut Self
    where
        K: AsRef<OsStr>,
        V: AsRef<OsStr>;

    fn envs<I, K, V>(&mut self, envs: I) -> &mut Self
    where
        I: IntoIterator<Item = (K, V)>,
        K: AsRef<OsStr>,
        V: AsRef<OsStr>;

    fn stdout<T>(&mut self, stdout: T) -> &mut Self
    where
        T: Into<Stdio>;

    fn stderr<T>(&mut self, stderr: T) -> &mut Self
    where
        T: Into<Stdio>;

    fn start(self) -> Result<Self::Process, RunnerError>;
}

pub trait RunnerProcess {
    
    
    
    
    
    
    
    
    
    
    fn try_wait(&mut self) -> io::Result<Option<process::ExitStatus>>;

    
    
    
    
    
    
    
    
    
    fn wait(&mut self, timeout: time::Duration) -> io::Result<process::ExitStatus>;

    
    fn running(&mut self) -> bool;

    
    
    fn kill(&mut self) -> io::Result<process::ExitStatus>;
}

#[derive(Debug, Error)]
pub enum RunnerError {
    #[error("IO Error: {0}")]
    Io(#[from] io::Error),
    #[error("PrefReader Error: {0}")]
    PrefReader(#[from] PrefReaderError),
}




fn is_valid_env_path(path: &OsStr) -> bool {
    let path = path.to_string_lossy();
    if cfg!(target_os = "windows") {
        !path.contains('/') && (path.chars().nth(1) == Some(':') || path.starts_with(r"\\"))
    } else {
        path.starts_with('/') || path.starts_with('~')
    }
}


#[derive(Debug, Default)]
pub enum RunnerProfile {
    
    
    #[default]
    None,
    
    
    Existing(Profile),
    
    Temporary,
}







#[derive(Debug)]
struct SessionData {
    profile: Option<Profile>,
    root: Option<TempDir>,
    prefix: String,
    temp_root: Option<PathBuf>,
}

impl SessionData {
    fn new(
        profile: RunnerProfile,
        prefix: &str,
        temp_root: Option<&Path>,
    ) -> io::Result<SessionData> {
        let mut session = SessionData {
            profile: None,
            root: None,
            prefix: prefix.to_owned(),
            temp_root: temp_root.map(Path::to_path_buf),
        };
        match profile {
            RunnerProfile::None => {}
            RunnerProfile::Existing(profile) => session.profile = Some(profile),
            RunnerProfile::Temporary => session.create_profile()?,
        }
        Ok(session)
    }

    #[cfg(test)]
    fn path(&self) -> Option<&Path> {
        self.root.as_ref().map(TempDir::path)
    }

    fn root(&mut self) -> io::Result<&Path> {
        if self.root.is_none() {
            let mut builder = Builder::new();
            builder.prefix(&self.prefix);
            self.root = Some(match self.temp_root {
                Some(ref temp_root) => builder.tempdir_in(temp_root),
                None => builder.tempdir(),
            }?);
        }
        Ok(self.root.as_ref().unwrap().path())
    }

    fn create_profile(&mut self) -> io::Result<()> {
        let path = self.root()?.join("profile");
        fs::create_dir(&path)?;
        self.profile = Some(Profile::new_from_path(&path)?);
        Ok(())
    }
}

fn uses_registered_profiles<'a>(mut args: impl Iterator<Item = &'a OsStr>) -> bool {
    args.any(|arg| {
        matches!(
            Arg::from(&arg.to_os_string()),
            Arg::NamedProfile | Arg::ProfileManager
        )
    })
}

#[derive(Debug)]
pub struct FirefoxProcess {
    process: Child,
    
    
    #[allow(dead_code)]
    session: SessionData,
}

impl FirefoxProcess {
    pub fn pid(&self) -> u32 {
        self.process.id()
    }
}

impl RunnerProcess for FirefoxProcess {
    fn try_wait(&mut self) -> io::Result<Option<process::ExitStatus>> {
        self.process.try_wait()
    }

    fn wait(&mut self, timeout: time::Duration) -> io::Result<process::ExitStatus> {
        let start = time::Instant::now();
        loop {
            match self.try_wait() {
                
                Ok(Some(status)) => return Ok(status),

                
                Ok(None) if start.elapsed() >= timeout => return self.kill(),

                
                Ok(None) => thread::sleep(time::Duration::from_millis(100)),

                Err(e) => return Err(e),
            }
        }
    }

    fn running(&mut self) -> bool {
        self.try_wait().unwrap().is_none()
    }

    fn kill(&mut self) -> io::Result<process::ExitStatus> {
        match self.try_wait() {
            
            Ok(Some(status)) => Ok(status),

            
            Ok(None) => {
                debug!("Killing process {}", self.process.id());
                self.process.kill()?;
                self.process.wait()
            }

            Err(e) => Err(e),
        }
    }
}

#[derive(Debug)]
pub struct FirefoxRunner {
    path: PathBuf,
    session: SessionData,
    args: Vec<OsString>,
    envs: HashMap<OsString, OsString>,
    stdout: Option<Stdio>,
    stderr: Option<Stdio>,
}

impl FirefoxRunner {
    
    
    
    
    
    
    
    
    
    
    pub fn new(
        path: &Path,
        profile: RunnerProfile,
        session_prefix: &str,
        temp_root: Option<&Path>,
    ) -> io::Result<FirefoxRunner> {
        Ok(FirefoxRunner {
            path: path.to_path_buf(),
            envs: HashMap::new(),
            session: SessionData::new(profile, session_prefix, temp_root)?,
            args: vec![],
            stdout: None,
            stderr: None,
        })
    }

    pub fn profile(&self) -> Option<&Profile> {
        self.session.profile.as_ref()
    }

    pub fn profile_mut(&mut self) -> Option<&mut Profile> {
        self.session.profile.as_mut()
    }

    
    
    
    
    
    
    fn set_session_envs(&mut self) -> io::Result<()> {
        let uses_registered_profiles =
            uses_registered_profiles(self.args.iter().map(|arg| arg.as_os_str()));

        for (name, description, dir_name) in [
            ("MOZ_APP_DATA", "application data", "app-data"),
            (
                "MOZ_LOCAL_APP_DATA",
                "local application data",
                "local-app-data",
            ),
        ] {
            let value = self
                .envs
                .get(OsStr::new(name))
                .cloned()
                .or_else(|| env::var_os(name));
            match value {
                Some(value) if !is_valid_env_path(&value) => warn!(
                    "{} is not an absolute native path and will be ignored by \
                     Firefox, which then uses the default {} directory: {}",
                    name,
                    description,
                    Path::new(&value).display()
                ),
                Some(value) => debug!(
                    "Using {} directory {} from {}",
                    description,
                    Path::new(&value).display(),
                    name
                ),
                None if uses_registered_profiles => debug!(
                    "Using default {} directory for a named profile or the profile manager",
                    description
                ),
                None => {
                    let path = self.session.root()?.join(dir_name);
                    debug!(
                        "Using temporary {} directory {}",
                        description,
                        path.display()
                    );
                    self.envs.insert(name.into(), path.into());
                }
            }
        }
        Ok(())
    }
}

impl Runner for FirefoxRunner {
    type Process = FirefoxProcess;

    fn arg<S>(&mut self, arg: S) -> &mut FirefoxRunner
    where
        S: AsRef<OsStr>,
    {
        self.args.push((&arg).into());
        self
    }

    fn args<I, S>(&mut self, args: I) -> &mut FirefoxRunner
    where
        I: IntoIterator<Item = S>,
        S: AsRef<OsStr>,
    {
        for arg in args {
            self.args.push((&arg).into());
        }
        self
    }

    fn env<K, V>(&mut self, key: K, value: V) -> &mut FirefoxRunner
    where
        K: AsRef<OsStr>,
        V: AsRef<OsStr>,
    {
        self.envs.insert((&key).into(), (&value).into());
        self
    }

    fn envs<I, K, V>(&mut self, envs: I) -> &mut FirefoxRunner
    where
        I: IntoIterator<Item = (K, V)>,
        K: AsRef<OsStr>,
        V: AsRef<OsStr>,
    {
        for (key, value) in envs {
            self.envs.insert((&key).into(), (&value).into());
        }
        self
    }

    fn stdout<T>(&mut self, stdout: T) -> &mut Self
    where
        T: Into<Stdio>,
    {
        self.stdout = Some(stdout.into());
        self
    }

    fn stderr<T>(&mut self, stderr: T) -> &mut Self
    where
        T: Into<Stdio>,
    {
        self.stderr = Some(stderr.into());
        self
    }

    fn start(mut self) -> Result<FirefoxProcess, RunnerError> {
        if let Some(profile) = self.profile_mut() {
            profile.user_prefs()?.write()?;
        }

        self.set_session_envs()?;

        let stdout = self.stdout.take().unwrap_or_else(Stdio::inherit);
        let stderr = self.stderr.take().unwrap_or_else(Stdio::inherit);

        let binary_path = platform::resolve_binary_path(&mut self.path);
        let mut cmd = Command::new(binary_path);
        cmd.args(&self.args[..])
            .envs(&self.envs)
            .stdout(stdout)
            .stderr(stderr);

        let mut seen_foreground = false;
        let mut seen_no_remote = false;
        let mut seen_profile = false;
        for arg in self.args.iter() {
            match arg.into() {
                Arg::Foreground => seen_foreground = true,
                Arg::NoRemote => seen_no_remote = true,
                Arg::Profile | Arg::NamedProfile | Arg::ProfileManager => seen_profile = true,
                Arg::Marionette
                | Arg::None
                | Arg::Other(_)
                | Arg::RemoteAllowHosts
                | Arg::RemoteAllowOrigins
                | Arg::RemoteAllowSystemAccess
                | Arg::RemoteDebuggingPort => {}
            }
        }
        
        
        if cfg!(target_os = "macos") && !seen_foreground {
            cmd.arg("-foreground");
        }
        if !seen_no_remote {
            cmd.arg("-no-remote");
        }
        if let Some(profile) = self.profile()
            && !seen_profile
        {
            cmd.arg("-profile").arg(&profile.path);
        }

        info!("Running command: {:?}", cmd);
        let process = cmd.spawn()?;
        Ok(FirefoxProcess {
            process,
            session: self.session,
        })
    }
}

#[cfg(all(not(target_os = "macos"), unix))]
pub mod platform {
    use crate::path::find_binary;
    use std::path::PathBuf;

    pub fn resolve_binary_path(path: &mut PathBuf) -> &PathBuf {
        path
    }

    fn running_as_snap() -> bool {
        std::env::var("SNAP_INSTANCE_NAME")
            .or_else(|_| {
                
                std::env::var("SNAP_NAME")
            })
            .map(|name| !name.is_empty())
            .unwrap_or(false)
    }

    
    pub fn firefox_default_path() -> Option<PathBuf> {
        if running_as_snap() {
            return Some(PathBuf::from(
                "/snap/firefox/current/usr/lib/firefox/firefox",
            ));
        }
        find_binary("firefox")
    }

    pub fn arg_prefix_char(c: char) -> bool {
        c == '-'
    }
}

#[cfg(target_os = "macos")]
pub mod platform {
    use crate::path::{find_binary, is_app_bundle, is_binary};
    use plist::Value;
    use std::path::PathBuf;

    
    
    
    pub fn resolve_binary_path(path: &mut PathBuf) -> &PathBuf {
        if path.as_path().is_dir() {
            let mut info_plist = path.clone();
            info_plist.push("Contents");
            info_plist.push("Info.plist");
            if let Ok(plist) = Value::from_file(&info_plist) {
                if let Some(dict) = plist.as_dictionary() {
                    if let Some(Value::String(s)) = dict.get("CFBundleExecutable") {
                        path.push("Contents");
                        path.push("MacOS");
                        path.push(s);
                    }
                }
            }
        }
        path
    }

    
    
    
    
    
    pub fn firefox_default_path() -> Option<PathBuf> {
        if let Some(path) = find_binary("firefox") {
            return Some(path);
        }
        let home = dirs::home_dir();
        for &(prefix_home, trial_path) in [
            (false, "/Applications/Firefox.app"),
            (true, "Applications/Firefox.app"),
            (false, "/Applications/Firefox Developer Edition.app"),
            (true, "Applications/Firefox Developer Edition.app"),
            (false, "/Applications/Firefox Nightly.app"),
            (true, "Applications/Firefox Nightly.app"),
        ]
        .iter()
        {
            let path = match (home.as_ref(), prefix_home) {
                (Some(home_dir), true) => home_dir.join(trial_path),
                (None, true) => continue,
                (_, false) => PathBuf::from(trial_path),
            };

            if is_binary(&path) || is_app_bundle(&path) {
                return Some(path);
            }
        }

        None
    }

    pub fn arg_prefix_char(c: char) -> bool {
        c == '-'
    }
}

#[cfg(target_os = "windows")]
pub mod platform {
    use crate::path::{find_binary, is_binary};
    use std::io::Error;
    use std::path::{Path, PathBuf};
    use winreg::RegKey;
    use winreg::enums::*;

    pub fn resolve_binary_path(path: &mut PathBuf) -> &PathBuf {
        path
    }

    
    
    
    pub fn firefox_default_path() -> Option<PathBuf> {
        if let Ok(Some(path)) = firefox_registry_path() {
            if is_binary(&path) {
                return Some(path);
            }
        };
        find_binary("firefox.exe")
    }

    
    
    
    
    
    
    fn is_browser_dir(path: &Path) -> bool {
        path.parent()
            .is_some_and(|install_dir| install_dir.join("browser").is_dir())
    }

    fn firefox_registry_path() -> Result<Option<PathBuf>, Error> {
        let hklm = RegKey::predef(HKEY_LOCAL_MACHINE);
        for subtree_key in ["SOFTWARE", "SOFTWARE\\WOW6432Node"].iter() {
            let subtree = hklm.open_subkey_with_flags(subtree_key, KEY_READ)?;
            let mozilla_org = match subtree.open_subkey_with_flags("mozilla.org\\Mozilla", KEY_READ)
            {
                Ok(val) => val,
                Err(_) => continue,
            };
            let current_version: String = mozilla_org.get_value("CurrentVersion")?;
            let mozilla = subtree.open_subkey_with_flags("Mozilla", KEY_READ)?;
            for key_res in mozilla.enum_keys() {
                let key = key_res?;
                let section_data = mozilla.open_subkey_with_flags(&key, KEY_READ)?;
                let version: Result<String, _> = section_data.get_value("GeckoVer");
                if let Ok(ver) = version {
                    if ver == current_version {
                        let mut bin_key = key.to_owned();
                        bin_key.push_str("\\bin");
                        if let Ok(bin_subtree) = mozilla.open_subkey_with_flags(bin_key, KEY_READ) {
                            let path_to_exe: Result<String, _> = bin_subtree.get_value("PathToExe");
                            if let Ok(path_to_exe) = path_to_exe {
                                let path = PathBuf::from(path_to_exe);
                                if is_browser_dir(&path) && is_binary(&path) {
                                    return Ok(Some(path));
                                }
                            }
                        }
                    }
                }
            }
        }
        Ok(None)
    }

    pub fn arg_prefix_char(c: char) -> bool {
        c == '/' || c == '-'
    }
}

#[cfg(not(any(unix, target_os = "windows")))]
pub mod platform {
    use std::path::PathBuf;

    
    pub fn resolve_binary_path(path: &mut PathBuf) -> &PathBuf {
        path
    }

    
    
    pub fn firefox_default_path() -> Option<PathBuf> {
        None
    }

    pub fn arg_prefix_char(c: char) -> bool {
        c == '-'
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[cfg(target_os = "windows")]
    const CUSTOM_PATH: &str = r"C:\custom";
    #[cfg(not(target_os = "windows"))]
    const CUSTOM_PATH: &str = "/custom";

    #[test]
    fn test_is_valid_env_path() {
        #[cfg(target_os = "windows")]
        let (valid, invalid): (&[&str], &[&str]) = (
            &[r"C:\custom", r"c:\custom", r"\\server\share\custom"],
            &[
                "C:/custom",
                r"\\server/share",
                r"\custom",
                "/custom",
                "~",
                "~/custom",
                r"~user\custom",
            ],
        );
        #[cfg(not(target_os = "windows"))]
        let (valid, invalid): (&[&str], &[&str]) = (
            &["/", "/custom", "~", "~/custom", "~user/custom"],
            &[
                r"C:\custom",
                "C:/custom",
                r"\\server\share\custom",
                r"\custom",
            ],
        );

        for path in valid {
            assert!(is_valid_env_path(OsStr::new(path)), "{}", path);
        }
        for path in invalid
            .iter()
            .chain(&["", "custom", "./custom", "../custom"])
        {
            assert!(!is_valid_env_path(OsStr::new(path)), "{}", path);
        }
    }

    fn new_runner(temp_root: &TempDir, profile: RunnerProfile) -> FirefoxRunner {
        FirefoxRunner::new(
            Path::new("firefox"),
            profile,
            "mozrunner",
            Some(temp_root.path()),
        )
        .unwrap()
    }

    #[test]
    fn test_temporary_profile() {
        let temp_root = TempDir::new().unwrap();
        let runner = new_runner(&temp_root, RunnerProfile::Temporary);

        let profile = runner.profile().expect("profile");
        assert!(profile.path.is_dir());
        assert!(profile.temp_dir.is_none());

        let root = runner.session.path().unwrap().to_path_buf();
        assert_eq!(root.parent(), Some(temp_root.path()));
        assert!(
            root.file_name()
                .unwrap()
                .to_string_lossy()
                .starts_with("mozrunner")
        );
        assert_eq!(profile.path, root.join("profile"));
        drop(runner);
        assert!(!root.exists());
    }

    #[test]
    fn test_existing_profile() {
        let temp_root = TempDir::new().unwrap();
        let profile = Profile::new_from_path(Path::new(CUSTOM_PATH)).unwrap();
        let runner = new_runner(&temp_root, RunnerProfile::Existing(profile));

        assert!(runner.session.path().is_none());
        assert_eq!(runner.profile().unwrap().path, PathBuf::from(CUSTOM_PATH));
    }

    #[test]
    fn test_no_profile() {
        let temp_root = TempDir::new().unwrap();
        let runner = new_runner(&temp_root, RunnerProfile::None);

        assert!(runner.session.path().is_none());
        assert!(runner.profile().is_none());
    }

    #[test]
    fn test_session_envs() {
        let temp_root = TempDir::new().unwrap();
        let mut runner = new_runner(&temp_root, RunnerProfile::None);
        runner.env("MOZ_LOCAL_APP_DATA", CUSTOM_PATH);
        runner.set_session_envs().unwrap();

        if env::var_os("MOZ_APP_DATA").is_none() {
            let root = runner.session.path().expect("session directory");
            assert_eq!(
                runner.envs.get(OsStr::new("MOZ_APP_DATA")),
                Some(&root.join("app-data").into_os_string())
            );
        }
        assert_eq!(
            runner.envs.get(OsStr::new("MOZ_LOCAL_APP_DATA")),
            Some(&OsString::from(CUSTOM_PATH))
        );
    }

    #[test]
    fn test_session_envs_invalid_env_path() {
        let temp_root = TempDir::new().unwrap();
        let mut runner = new_runner(&temp_root, RunnerProfile::None);
        runner
            .env("MOZ_APP_DATA", "custom")
            .env("MOZ_LOCAL_APP_DATA", "custom");
        runner.set_session_envs().unwrap();

        for name in ["MOZ_APP_DATA", "MOZ_LOCAL_APP_DATA"] {
            assert_eq!(
                runner.envs.get(OsStr::new(name)),
                Some(&OsString::from("custom"))
            );
        }
        assert!(runner.session.path().is_none());
    }

    #[test]
    fn test_session_envs_registered_profiles() {
        for arg in ["-P", "-ProfileManager"] {
            let temp_root = TempDir::new().unwrap();
            let mut runner = new_runner(&temp_root, RunnerProfile::None);
            runner.arg(arg);
            runner.set_session_envs().unwrap();

            assert!(!runner.envs.contains_key(OsStr::new("MOZ_APP_DATA")));
            assert!(!runner.envs.contains_key(OsStr::new("MOZ_LOCAL_APP_DATA")));
            assert!(runner.session.path().is_none());

            let mut runner = new_runner(&temp_root, RunnerProfile::None);
            runner.arg(arg).env("MOZ_APP_DATA", CUSTOM_PATH);
            runner.set_session_envs().unwrap();

            assert_eq!(
                runner.envs.get(OsStr::new("MOZ_APP_DATA")),
                Some(&OsString::from(CUSTOM_PATH))
            );
            assert!(!runner.envs.contains_key(OsStr::new("MOZ_LOCAL_APP_DATA")));
            assert!(runner.session.path().is_none());
        }
    }
}
