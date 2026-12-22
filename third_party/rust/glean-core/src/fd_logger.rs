



use std::fs::File;
use std::io::Write;
use std::sync::RwLock;

#[cfg(target_os = "windows")]
use std::os::windows::io::FromRawHandle;

#[cfg(target_os = "windows")]
use std::ffi::c_void;

#[cfg(not(target_os = "windows"))]
use std::os::unix::io::FromRawFd;

use serde::Serialize;









pub struct FdLogger {
    pub file: RwLock<File>,
}

#[derive(Serialize)]
struct FdLoggingRecord {
    level: String,
    message: String,
    target: String,
}















#[cfg(target_os = "windows")]
unsafe fn get_file_from_fd(handle: u64) -> Option<File> {
    Some(File::from_raw_handle(handle as *mut c_void))
}












#[cfg(not(target_os = "windows"))]
unsafe fn get_file_from_fd(fd: u64) -> Option<File> {
    if let Ok(raw_fd) = i32::try_from(fd) {
        Some(File::from_raw_fd(raw_fd))
    } else {
        None
    }
}

impl FdLogger {
    pub unsafe fn new(fd: u64) -> Option<Self> {
        Some(FdLogger {
            file: RwLock::new(get_file_from_fd(fd)?),
        })
    }
}

impl log::Log for FdLogger {
    fn enabled(&self, _metadata: &log::Metadata) -> bool {
        
        
        
        true
    }

    fn log(&self, record: &log::Record) {
        
        
        
        
        let payload = FdLoggingRecord {
            level: record.level().to_string(),
            message: record.args().to_string(),
            target: record.target().to_string(),
        };
        let mut file = self.file.write().unwrap(); 
        let _ = serde_json::to_writer(&mut *file, &payload);
    }

    fn flush(&self) {
        let _ = self.file.write().unwrap().flush();
    }
}
