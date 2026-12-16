use std::ops::Deref;
use std::sync::Arc;




#[derive(Debug)]
pub struct RawModuleData {
    base_ptr: *const u8,
    pub(crate) byte_len: usize,
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    backing: Backing,
}

#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
#[derive(Debug)]
enum Backing {
    
    Borrowed,
    
    Mapping,
}

impl RawModuleData {
    
    
    
    
    
    pub unsafe fn new(base_ptr: *const u8, byte_len: usize) -> Self {
        Self {
            base_ptr,
            byte_len,
            #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
            backing: Backing::Borrowed,
        }
    }

    
    
    
    
    
    
    
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    pub unsafe fn from_mapping(addr: *const u8, len: usize) -> Self {
        Self {
            base_ptr: addr,
            byte_len: len,
            backing: Backing::Mapping,
        }
    }

    pub fn slice(
        self: &Arc<Self>,
        start_byte_offset: usize,
        byte_len: usize,
    ) -> Option<ModuleDataSlice> {
        if start_byte_offset > self.byte_len {
            return None;
        }
        let end_byte_offset = start_byte_offset.checked_add(byte_len)?;
        if end_byte_offset > self.byte_len {
            return None;
        }
        Some(ModuleDataSlice::Mapped {
            module_data: Arc::clone(self),
            start_byte_offset,
            byte_len,
        })
    }

    
    
    
    unsafe fn make_u8_slice(&self, start_byte_offset: usize, byte_len: usize) -> &[u8] {
        let start_ptr = unsafe { self.base_ptr.byte_add(start_byte_offset) };
        unsafe { std::slice::from_raw_parts(start_ptr, byte_len) }
    }
}

#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
impl Drop for RawModuleData {
    fn drop(&mut self) {
        if let Backing::Mapping = self.backing {
            unsafe { crate::elf_file::unmap(self.base_ptr, self.byte_len) };
        }
    }
}

unsafe impl Send for RawModuleData {}
unsafe impl Sync for RawModuleData {}




#[derive(Debug)]
pub enum ModuleDataSlice {
    Mapped {
        module_data: Arc<RawModuleData>,
        start_byte_offset: usize,
        byte_len: usize,
    },
    Owned(Arc<[u8]>),
}

impl Deref for ModuleDataSlice {
    type Target = [u8];

    fn deref(&self) -> &[u8] {
        match self {
            
            Self::Mapped {
                module_data,
                start_byte_offset,
                byte_len,
            } => unsafe { module_data.make_u8_slice(*start_byte_offset, *byte_len) },
            Self::Owned(data) => data,
        }
    }
}
