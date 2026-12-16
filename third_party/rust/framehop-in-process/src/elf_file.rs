


























































































use std::ffi::c_void;
use std::fs::File;
use std::io::ErrorKind;
use std::ops::Range;
use std::os::fd::AsRawFd;
use std::os::unix::fs::{FileExt, MetadataExt};
use std::sync::Arc;

use object::LittleEndian;
use object::elf::{PF_W, PT_LOAD, ProgramHeader64};
use object::pod::bytes_of_slice;

use super::module_data::RawModuleData;

unsafe extern "C" {
    fn mmap(addr: *mut c_void, len: usize, prot: i32, flags: i32, fd: i32, off: i64)
    -> *mut c_void;
    fn munmap(addr: *mut c_void, len: usize) -> i32;
    #[cfg(any(target_os = "linux", target_os = "android"))]
    fn getauxval(kind: u64) -> u64;
}

const PROT_READ: i32 = 1;
const MAP_PRIVATE: i32 = 2;
const MAP_FAILED: *mut c_void = !0usize as *mut c_void;

#[cfg(any(target_os = "linux", target_os = "android"))]
fn page_size() -> u64 {
    const AT_PAGESZ: u64 = 6;
    unsafe { getauxval(AT_PAGESZ) }
}

#[cfg(target_os = "freebsd")]
fn page_size() -> u64 {
    let mut page_size: std::ffi::c_int = 0;
    let size = std::ffi::c_int::try_from(size_of_val(&page_size)).unwrap();
    let result = unsafe { libc::elf_aux_info(libc::AT_PAGESZ, (&raw mut page_size).cast(), size) };
    if result == 0 {
        u64::try_from(page_size).unwrap_or(0)
    } else {
        0
    }
}


#[cfg(all(test, any(target_os = "linux", target_os = "android")))]
pub fn vdso_address() -> Option<u64> {
    const AT_SYSINFO_EHDR: u64 = 33;
    Some(unsafe { getauxval(AT_SYSINFO_EHDR) }).filter(|&addr| addr != 0)
}





#[cfg(target_os = "freebsd")]
pub fn vdso_address() -> Option<u64> {
    
    #[derive(Clone, Copy)]
    #[repr(C)]
    struct AuxInfo {
        kind: u64,
        value: u64,
    }
    
    const AT_KPRELOAD: u64 = 34;

    let mib = [
        libc::CTL_KERN,
        libc::KERN_PROC,
        libc::KERN_PROC_AUXV,
        unsafe { libc::getpid() },
    ];
    let mut auxv = vec![AuxInfo { kind: 0, value: 0 }; 256];
    let mut len = size_of_val(auxv.as_slice());
    let result = unsafe {
        libc::sysctl(
            mib.as_ptr(),
            4,
            auxv.as_mut_ptr().cast(),
            &raw mut len,
            std::ptr::null(),
            0,
        )
    };
    if result != 0 {
        return None;
    }
    auxv[..len / size_of::<AuxInfo>()]
        .iter()
        .find(|entry| entry.kind == AT_KPRELOAD)
        .map(|entry| entry.value)
        .filter(|&addr| addr != 0)
}



pub struct LoadSegment {
    pub svma: Range<u64>,
    pub data_offset: usize,
}


pub struct ModuleFile {
    pub path: String,
    
    pub elf_offset: u64,
    
    dev: u64,
    inode: u64,
}


#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum MapError {
    
    
    Transient,
    
    
    Unsupported,
}

fn io_error(error: &std::io::Error) -> MapError {
    match error.kind() {
        ErrorKind::NotFound | ErrorKind::PermissionDenied | ErrorKind::UnexpectedEof => {
            MapError::Unsupported
        }
        _ => MapError::Transient,
    }
}


pub enum ModuleSource {
    File(ModuleFile),
    Vdso,
}


struct Mapping {
    range: Range<u64>,
    
    offset: u64,
    kind: MappingKind,
}

enum MappingKind {
    Vdso,
    
    File {
        path: String,
        dev: u64,
        inode: u64,
    },
    Other,
}



#[cfg(any(target_os = "linux", target_os = "android"))]
fn makedev(major: u64, minor: u64) -> u64 {
    ((major & 0xffff_f000) << 32)
        | ((major & 0xfff) << 8)
        | ((minor & 0xffff_ff00) << 12)
        | (minor & 0xff)
}



#[cfg(any(target_os = "linux", target_os = "android"))]
fn parse_maps_line(line: &str) -> Option<Mapping> {
    let mut fields = line.split_ascii_whitespace();
    let range = fields.next()?;
    let _perms = fields.next()?;
    let offset = u64::from_str_radix(fields.next()?, 16).ok()?;
    let dev = fields.next()?;
    let inode = fields.next()?;
    let path = fields.collect::<Vec<_>>().join(" ");
    let (start, end) = range.split_once('-')?;
    let range = u64::from_str_radix(start, 16).ok()?..u64::from_str_radix(end, 16).ok()?;
    let kind = if path == "[vdso]" {
        MappingKind::Vdso
    } else if inode != "0" && path.starts_with('/') && !path.ends_with(" (deleted)") {
        let (major, minor) = dev.split_once(':')?;
        MappingKind::File {
            path,
            dev: makedev(
                u64::from_str_radix(major, 16).ok()?,
                u64::from_str_radix(minor, 16).ok()?,
            ),
            inode: inode.parse().ok()?,
        }
    } else {
        MappingKind::Other
    };
    Some(Mapping {
        range,
        offset,
        kind,
    })
}

#[cfg(any(target_os = "linux", target_os = "android"))]
fn memory_map() -> Result<Vec<Mapping>, ()> {
    let maps = std::fs::read_to_string("/proc/self/maps").map_err(|_| ())?;
    Ok(maps.lines().filter_map(parse_maps_line).collect())
}



#[cfg(target_os = "freebsd")]
fn memory_map() -> Result<Vec<Mapping>, ()> {
    use std::ptr::{null, null_mut};

    let mib = [
        libc::CTL_KERN,
        libc::KERN_PROC,
        libc::KERN_PROC_VMMAP,
        unsafe { libc::getpid() },
    ];
    let mut buf = Vec::<u8>::new();
    loop {
        let mut len = 0;
        if unsafe { libc::sysctl(mib.as_ptr(), 4, null_mut(), &raw mut len, null(), 0) } != 0 {
            return Err(());
        }
        
        len = len * 4 / 3;
        buf.resize(len, 0);
        let result = unsafe {
            libc::sysctl(
                mib.as_ptr(),
                4,
                buf.as_mut_ptr().cast(),
                &raw mut len,
                null(),
                0,
            )
        };
        if result == 0 {
            buf.truncate(len);
            break;
        }
        if std::io::Error::last_os_error().raw_os_error() != Some(libc::ENOMEM) {
            return Err(());
        }
    }

    let vdso = vdso_address();
    let mut mappings = Vec::new();
    let mut rest = &buf[..];
    
    while let Some(size) = rest.get(..4) {
        let Ok(size) = usize::try_from(i32::from_ne_bytes(size.try_into().unwrap())) else {
            break;
        };
        if size < std::mem::offset_of!(libc::kinfo_vmentry, kve_path) || size > rest.len() {
            break;
        }
        let mut entry: libc::kinfo_vmentry = unsafe { std::mem::zeroed() };
        let copied = size.min(size_of::<libc::kinfo_vmentry>());
        unsafe {
            std::ptr::copy_nonoverlapping(rest.as_ptr(), (&raw mut entry).cast::<u8>(), copied);
        }
        rest = &rest[size..];

        let range = entry.kve_start..entry.kve_end;
        let path_bytes: &[u8] = unsafe {
            std::slice::from_raw_parts(entry.kve_path.as_ptr().cast(), size_of_val(&entry.kve_path))
        };
        let path = std::ffi::CStr::from_bytes_until_nul(path_bytes)
            .ok()
            .and_then(|path| path.to_str().ok())
            .unwrap_or("");
        let kind = if vdso.is_some_and(|vdso| range.contains(&vdso)) {
            MappingKind::Vdso
        } else if entry.kve_type == libc::KVME_TYPE_VNODE && path.starts_with('/') {
            MappingKind::File {
                path: path.to_owned(),
                dev: entry.kve_vn_fsid,
                inode: entry.kve_vn_fileid,
            }
        } else {
            MappingKind::Other
        };
        mappings.push(Mapping {
            range,
            offset: entry.kve_offset,
            kind,
        });
    }
    Ok(mappings)
}





pub fn find_module_sources(modules: &[(u64, u64)]) -> Result<Vec<Option<ModuleSource>>, ()> {
    let mut sources: Vec<Option<ModuleSource>> = modules.iter().map(|_| None).collect();
    for mapping in memory_map()? {
        for (source, &(addr, first_load_offset)) in sources.iter_mut().zip(modules) {
            if source.is_some() || !mapping.range.contains(&addr) {
                continue;
            }
            match &mapping.kind {
                MappingKind::Vdso => *source = Some(ModuleSource::Vdso),
                MappingKind::File { path, dev, inode } => {
                    let Some(elf_offset) = (mapping.offset + (addr - mapping.range.start))
                        .checked_sub(first_load_offset)
                    else {
                        continue;
                    };
                    *source = Some(ModuleSource::File(ModuleFile {
                        path: path.clone(),
                        elf_offset,
                        dev: *dev,
                        inode: *inode,
                    }));
                }
                MappingKind::Other => {}
            }
        }
    }
    Ok(sources)
}

fn read_only_loads(
    phdrs: &[ProgramHeader64<LittleEndian>],
) -> impl Iterator<Item = (u64, u64, u64)> {
    let endian = LittleEndian;
    phdrs.iter().filter_map(move |phdr| {
        let filesz = phdr.p_filesz.get(endian);
        (phdr.p_type.get(endian) == PT_LOAD
            && phdr.p_flags.get(endian).0 & PF_W.0 == 0
            && filesz > 0)
            .then(|| (phdr.p_vaddr.get(endian), phdr.p_offset.get(endian), filesz))
    })
}



pub fn map_module_file(
    file: &ModuleFile,
    phdrs: &[ProgramHeader64<LittleEndian>],
) -> Result<(Arc<RawModuleData>, Vec<LoadSegment>), MapError> {
    use MapError::{Transient, Unsupported};

    let f = File::open(&file.path).map_err(|e| io_error(&e))?;
    let metadata = f.metadata().map_err(|e| io_error(&e))?;
    if metadata.ino() != file.inode || metadata.dev() != file.dev {
        return Err(Unsupported);
    }
    let file_len = metadata.len();

    let mut ehdr = [0u8; 64];
    f.read_exact_at(&mut ehdr, file.elf_offset)
        .map_err(|e| io_error(&e))?;
    
    if ehdr[0..6] != *b"\x7fELF\x02\x01" {
        return Err(Unsupported);
    }
    let e_phoff = u64::from_le_bytes(ehdr[32..40].try_into().unwrap());
    let e_phentsize = u16::from_le_bytes(ehdr[54..56].try_into().unwrap());
    let e_phnum = u16::from_le_bytes(ehdr[56..58].try_into().unwrap());
    let expected = bytes_of_slice(phdrs);
    if usize::from(e_phentsize) != size_of::<ProgramHeader64<LittleEndian>>()
        || usize::from(e_phnum) != phdrs.len()
    {
        return Err(Unsupported);
    }
    let mut file_phdrs = vec![0u8; expected.len()];
    let phdrs_offset = file.elf_offset.checked_add(e_phoff).ok_or(Unsupported)?;
    f.read_exact_at(&mut file_phdrs, phdrs_offset)
        .map_err(|e| io_error(&e))?;
    if file_phdrs != expected {
        return Err(Unsupported);
    }

    
    
    let lo = read_only_loads(phdrs)
        .map(|(_, off, _)| off)
        .min()
        .ok_or(Unsupported)?;
    let hi = read_only_loads(phdrs)
        .map(|(_, off, size)| off.checked_add(size))
        .try_fold(0, |max, end| end.map(|end| max.max(end)))
        .ok_or(Unsupported)?;
    let page_size = page_size().max(4096);
    let map_start = file.elf_offset.checked_add(lo).ok_or(Unsupported)? & !(page_size - 1);
    let map_end = file.elf_offset.checked_add(hi).ok_or(Unsupported)?;
    if map_end > file_len {
        return Err(Unsupported);
    }
    let map_len = usize::try_from(map_end - map_start).map_err(|_| Unsupported)?;
    let map_offset = i64::try_from(map_start).map_err(|_| Unsupported)?;
    let addr = unsafe {
        mmap(
            std::ptr::null_mut(),
            map_len,
            PROT_READ,
            MAP_PRIVATE,
            f.as_raw_fd(),
            map_offset,
        )
    };
    if addr == MAP_FAILED {
        return Err(Transient);
    }
    let data = Arc::new(unsafe { RawModuleData::from_mapping(addr.cast(), map_len) });
    let loads = read_only_loads(phdrs)
        .map(|(vaddr, off, size)| LoadSegment {
            svma: vaddr..vaddr + size,
            data_offset: (file.elf_offset + off - map_start) as usize,
        })
        .collect();
    Ok((data, loads))
}








pub unsafe fn borrow_vdso(
    base_avma: u64,
    phdrs: &[ProgramHeader64<LittleEndian>],
) -> Result<(Arc<RawModuleData>, Vec<LoadSegment>), ()> {
    let lo = read_only_loads(phdrs)
        .map(|(vaddr, _, _)| vaddr)
        .min()
        .ok_or(())?;
    let hi = read_only_loads(phdrs)
        .map(|(vaddr, _, size)| vaddr + size)
        .max()
        .ok_or(())?;
    
    
    let data = unsafe { RawModuleData::new((base_avma + lo) as *const u8, (hi - lo) as usize) };
    let loads = read_only_loads(phdrs)
        .map(|(vaddr, _, size)| LoadSegment {
            svma: vaddr..vaddr + size,
            data_offset: (vaddr - lo) as usize,
        })
        .collect();
    Ok((Arc::new(data), loads))
}





pub unsafe fn unmap(addr: *const u8, len: usize) {
    unsafe { munmap(addr.cast_mut().cast(), len) };
}
