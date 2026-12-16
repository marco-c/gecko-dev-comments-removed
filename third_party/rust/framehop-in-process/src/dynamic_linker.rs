














use std::ffi::{c_char, c_int, c_void};
use std::mem::offset_of;

use object::LittleEndian;
use object::elf::ProgramHeader64;




#[repr(C)]
pub struct DlPhdrInfo {
    pub addr: u64,
    pub name: *const c_char,
    pub phdr: *const ProgramHeader64<LittleEndian>,
    pub phnum: u16,
    adds: u64,
    subs: u64,
}

type DlIterateCallback = unsafe extern "C" fn(*mut DlPhdrInfo, usize, *mut c_void) -> c_int;

unsafe extern "C" {
    fn dl_iterate_phdr(callback: Option<DlIterateCallback>, data: *mut c_void) -> c_int;
}


#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct LoadCounters {
    pub adds: u64,
    pub subs: u64,
}

impl DlPhdrInfo {
    
    
    
    
    
    unsafe fn counters(info: *const Self, size: usize) -> Option<LoadCounters> {
        if size < offset_of!(DlPhdrInfo, subs) + size_of::<u64>() {
            return None;
        }
        Some(unsafe {
            LoadCounters {
                adds: (*info).adds,
                subs: (*info).subs,
            }
        })
    }
}


pub struct LoadedModule {
    pub addr: u64,
    
    #[cfg(test)]
    pub name: String,
    pub phdrs_ptr: usize,
    pub phdrs: Vec<ProgramHeader64<LittleEndian>>,
}

pub struct ModuleScan {
    pub counters: Option<LoadCounters>,
    pub modules: Vec<LoadedModule>,
}








pub unsafe fn scan(unchanged_since: Option<LoadCounters>) -> Option<ModuleScan> {
    struct State {
        first: bool,
        unchanged_since: Option<LoadCounters>,
        unchanged: bool,
        scan: ModuleScan,
    }

    unsafe extern "C" fn callback(info: *mut DlPhdrInfo, size: usize, data: *mut c_void) -> c_int {
        let state = unsafe { &mut *data.cast::<State>() };
        if state.first {
            state.first = false;
            state.scan.counters = unsafe { DlPhdrInfo::counters(info, size) };
            if state.scan.counters.is_some() && state.scan.counters == state.unchanged_since {
                state.unchanged = true;
                return 1;
            }
        }
        let (addr, phdr, phnum) = unsafe { ((*info).addr, (*info).phdr, (*info).phnum) };
        let phdrs = if phdr.is_null() {
            Vec::new()
        } else {
            unsafe { std::slice::from_raw_parts(phdr, usize::from(phnum)) }.to_vec()
        };
        #[cfg(test)]
        let name = {
            let name = unsafe { (*info).name };
            if name.is_null() {
                String::new()
            } else {
                unsafe { std::ffi::CStr::from_ptr(name) }
                    .to_string_lossy()
                    .into_owned()
            }
        };
        state.scan.modules.push(LoadedModule {
            addr,
            #[cfg(test)]
            name,
            phdrs_ptr: phdr as usize,
            phdrs,
        });
        0
    }

    let mut state = State {
        first: true,
        unchanged_since,
        unchanged: false,
        scan: ModuleScan {
            counters: None,
            modules: Vec::new(),
        },
    };
    unsafe { dl_iterate_phdr(Some(callback), (&raw mut state).cast()) };
    (!state.unchanged).then_some(state.scan)
}
