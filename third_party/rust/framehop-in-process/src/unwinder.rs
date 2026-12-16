use std::cell::UnsafeCell;
use std::collections::{HashMap, HashSet};
#[cfg(target_os = "macos")]
use std::ffi::c_void;
use std::ops::Range;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Arc, Mutex, MutexGuard, PoisonError};

use framehop::{
    CacheNative, ExplicitModuleSectionInfo, FrameAddress, Module, MustNotAllocateDuringUnwind,
    SharedCacheNative, UnwindRegsNative, UnwinderNative,
};

#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
use crate::dynamic_linker::{self, LoadCounters, LoadedModule as ListedModule};
#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
use crate::elf::get_module_elf;
#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
use crate::elf_file::{MapError, ModuleSource, borrow_vdso, find_module_sources, map_module_file};
#[cfg(target_os = "macos")]
use crate::macho::get_module_macho;
#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
use object::LittleEndian;
#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
use object::elf::ProgramHeader64;

use super::module_data::{ModuleDataSlice, RawModuleData};










































pub struct Unwinder {
    
    current: SnapshotCell,
    state: Mutex<State>,
    
    
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    refresh: Mutex<()>,
    caches: CachePool,
}


struct Snapshot {
    framehop: UnwinderNative<ModuleDataSlice>,
}



struct State {
    
    framehop: UnwinderNative<ModuleDataSlice>,
    all_modules: HashMap<usize, LoadedModule>,
    
    
    code_ranges: HashSet<u64>,
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    elf: ElfModuleList,
    
    
    retired: Vec<Arc<Snapshot>>,
}

struct LoadedModule {
    
    
    #[cfg_attr(not(any(test, target_os = "macos")), allow(dead_code))]
    data: Arc<RawModuleData>,
    
    
    
    framehop_key: u64,
    #[cfg(all(
        test,
        any(target_os = "linux", target_os = "android", target_os = "freebsd")
    ))]
    name: String,
}




struct SnapshotCell {
    locked: AtomicBool,
    snapshot: UnsafeCell<Arc<Snapshot>>,
}


unsafe impl Sync for SnapshotCell {}

struct SpinGuard<'a>(&'a AtomicBool);

impl Drop for SpinGuard<'_> {
    fn drop(&mut self) {
        self.0.store(false, Ordering::Release);
    }
}

impl SnapshotCell {
    fn new(snapshot: Arc<Snapshot>) -> Self {
        Self {
            locked: AtomicBool::new(false),
            snapshot: UnsafeCell::new(snapshot),
        }
    }

    fn lock(&self) -> SpinGuard<'_> {
        let mut spins = 0u32;
        while self
            .locked
            .compare_exchange_weak(false, true, Ordering::Acquire, Ordering::Relaxed)
            .is_err()
        {
            
            spins += 1;
            if spins < 64 {
                std::hint::spin_loop();
            } else {
                std::thread::yield_now();
            }
        }
        SpinGuard(&self.locked)
    }

    fn load(&self) -> Arc<Snapshot> {
        let _guard = self.lock();
        
        unsafe { (*self.snapshot.get()).clone() }
    }

    fn replace(&self, snapshot: Arc<Snapshot>) -> Arc<Snapshot> {
        let _guard = self.lock();
        
        unsafe { std::mem::replace(&mut *self.snapshot.get(), snapshot) }
    }
}



const CACHE_POOL_SIZE: usize = 4;

type Cache = CacheNative<MustNotAllocateDuringUnwind>;




struct CachePool {
    shared: Arc<SharedCacheNative>,
    slots: Box<[CacheSlot]>,
}

struct CacheSlot {
    in_use: AtomicBool,
    cache: UnsafeCell<Cache>,
}


unsafe impl Sync for CacheSlot {}

impl CachePool {
    fn new() -> Self {
        let shared = Arc::new(SharedCacheNative::new());
        let slots = (0..CACHE_POOL_SIZE)
            .map(|_| CacheSlot {
                in_use: AtomicBool::new(false),
                cache: UnsafeCell::new(Cache::with_shared(shared.clone())),
            })
            .collect();
        Self { shared, slots }
    }

    fn take(&self) -> WalkerCache<'_> {
        for slot in &self.slots {
            if slot
                .in_use
                .compare_exchange(false, true, Ordering::Acquire, Ordering::Relaxed)
                .is_ok()
            {
                return WalkerCache::Pooled(slot);
            }
        }
        WalkerCache::Owned(Box::new(Cache::with_shared(self.shared.clone())))
    }
}

enum WalkerCache<'a> {
    Pooled(&'a CacheSlot),
    Owned(Box<Cache>),
}






pub struct Walker<'a> {
    snapshot: Arc<Snapshot>,
    cache: WalkerCache<'a>,
}

impl std::fmt::Debug for Walker<'_> {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("Walker").finish_non_exhaustive()
    }
}

impl Drop for Walker<'_> {
    fn drop(&mut self) {
        if let WalkerCache::Pooled(slot) = self.cache {
            slot.in_use.store(false, Ordering::Release);
        }
    }
}

impl Walker<'_> {
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    #[allow(clippy::similar_names)] 
    pub unsafe fn walk_stack_and_collect(
        &mut self,
        init_regs: &Regs,
        stack: Range<*const usize>,
        pcs: &mut [usize],
        sps: &mut [usize],
    ) -> usize {
        let max_count = pcs.len().min(sps.len());
        if max_count == 0 {
            return 0;
        }
        let cache: &mut Cache = match &mut self.cache {
            
            WalkerCache::Pooled(slot) => unsafe { &mut *slot.cache.get() },
            WalkerCache::Owned(cache) => cache,
        };
        let framehop = &self.snapshot.framehop;
        let init_sp = init_regs.sp();
        let init_ip = init_regs.ip();
        let mut regs = init_regs.to_framehop_regs();

        let address_range = |start: *const u8, len: usize| {
            let start = start as u64;
            start..start.saturating_add(len as u64)
        };
        let written = [
            address_range(pcs.as_ptr().cast(), size_of_val(pcs)),
            address_range(sps.as_ptr().cast(), size_of_val(sps)),
        ];
        let stack_start = stack.start as u64;
        let stack_end = stack.end as u64;
        let word_size = size_of::<usize>() as u64;
        let mut read_stack = |addr: u64| {
            let word_end = addr.checked_add(word_size).ok_or(())?;
            if addr < stack_start
                || word_end > stack_end
                || !addr.is_multiple_of(align_of::<usize>() as u64)
                || written
                    .iter()
                    .any(|range| addr < range.end && word_end > range.start)
            {
                return Err(());
            }
            let offset = usize::try_from(addr - stack_start).map_err(|_| ())?;
            
            
            
            let value = unsafe { stack.start.byte_add(offset).read_volatile() };
            Ok(value as u64)
        };

        pcs[0] = init_ip as usize;
        sps[0] = init_sp as usize;

        let mut count = 1;
        let mut address = FrameAddress::InstructionPointer(init_ip);
        while count < max_count {
            let result = framehop.unwind_frame(address, &mut regs, cache, &mut read_stack);
            let Ok(Some(next_address)) = result else {
                break;
            };
            pcs[count] = next_address.address() as usize;
            sps[count] = regs.sp() as usize;
            count += 1;

            address = next_address;
        }

        count
    }
}



#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
#[derive(Default)]
struct ElfModuleList {
    identities: HashMap<usize, ElfModuleIdentity>,
    
    applied_counters: Option<LoadCounters>,
    
    applied_scan_time: u64,
    
    
    retry_pending: bool,
}




#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
struct ElfModuleIdentity {
    phdrs_ptr: usize,
    phdrs: Vec<ProgramHeader64<LittleEndian>>,
    
    
    
    in_unwinder: bool,
    seen_in_scan: bool,
}

#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
impl ElfModuleIdentity {
    fn matches(&self, module: &ListedModule) -> bool {
        self.phdrs_ptr == module.phdrs_ptr
            && object::pod::bytes_of_slice(self.phdrs.as_slice())
                == object::pod::bytes_of_slice(module.phdrs.as_slice())
    }
}



#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
#[derive(Clone, Copy, Debug)]
struct ModuleListVersion {
    has_counters: u64,
    adds: u64,
    subs: u64,
    scan_time: u64,
}

#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
impl ModuleListVersion {
    fn new(counters: Option<LoadCounters>, scan_time: u64) -> Self {
        match counters {
            Some(counters) => Self {
                has_counters: 1,
                adds: counters.adds,
                subs: counters.subs,
                scan_time,
            },
            None => Self {
                has_counters: 0,
                adds: 0,
                subs: 0,
                scan_time,
            },
        }
    }

    fn counters(self) -> Option<LoadCounters> {
        (self.has_counters != 0).then_some(LoadCounters {
            adds: self.adds,
            subs: self.subs,
        })
    }
}


#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
struct ElfModuleScan {
    scan: dynamic_linker::ModuleScan,
    time: u64,
}

#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
impl std::fmt::Debug for ElfModuleScan {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("ElfModuleScan")
            .field("modules", &self.scan.modules.len())
            .finish_non_exhaustive()
    }
}





#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
const RESCAN_INTERVAL: std::time::Duration = std::time::Duration::from_millis(100);


#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
fn scan_clock() -> u64 {
    static START: std::sync::OnceLock<std::time::Instant> = std::sync::OnceLock::new();
    let nanos = START
        .get_or_init(std::time::Instant::now)
        .elapsed()
        .as_nanos();
    u64::try_from(nanos).unwrap_or(u64::MAX - 1) + 1
}









#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
#[must_use]
unsafe fn scan_loaded_modules(since: ModuleListVersion) -> Option<ElfModuleScan> {
    let time = scan_clock();
    let counters = since.counters();
    if counters.is_none()
        && since.scan_time != 0
        && time.saturating_sub(since.scan_time) < RESCAN_INTERVAL.as_nanos() as u64
    {
        return None;
    }
    unsafe { dynamic_linker::scan(counters) }.map(|scan| ElfModuleScan { scan, time })
}







#[cfg(target_arch = "aarch64")]
#[derive(Debug, Clone)]
pub struct Regs {
    pc: u64,
    lr: u64,
    sp: u64,
    fp: u64,
}

#[cfg(target_arch = "aarch64")]
impl Regs {
    
    
    #[must_use]
    pub fn new(pc: u64, lr: u64, sp: u64, fp: u64) -> Self {
        Self { pc, lr, sp, fp }
    }

    fn ip(&self) -> u64 {
        self.pc
    }
    fn sp(&self) -> u64 {
        self.sp
    }
    fn to_framehop_regs(&self) -> UnwindRegsNative {
        UnwindRegsNative::new(self.lr, self.sp, self.fp)
    }
}







#[cfg(target_arch = "x86_64")]
#[derive(Debug, Clone)]
pub struct Regs {
    ip: u64,
    sp: u64,
    bp: u64,
}

#[cfg(target_arch = "x86_64")]
impl Regs {
    
    
    #[must_use]
    pub fn new(ip: u64, sp: u64, bp: u64) -> Self {
        Self { ip, sp, bp }
    }

    fn ip(&self) -> u64 {
        self.ip
    }
    fn sp(&self) -> u64 {
        self.sp
    }
    fn to_framehop_regs(&self) -> UnwindRegsNative {
        UnwindRegsNative::new(self.ip, self.sp, self.bp)
    }
}





#[cfg(any(
    target_arch = "riscv64",
    target_arch = "loongarch64",
    target_arch = "mips64"
))]
#[derive(Debug, Clone)]
pub struct Regs {
    pc: u64,
    ra: u64,
    sp: u64,
    fp: u64,
}

#[cfg(any(
    target_arch = "riscv64",
    target_arch = "loongarch64",
    target_arch = "mips64"
))]
impl Regs {
    
    
    
    #[must_use]
    pub fn new(pc: u64, ra: u64, sp: u64, fp: u64) -> Self {
        Self { pc, ra, sp, fp }
    }

    fn ip(&self) -> u64 {
        self.pc
    }
    fn sp(&self) -> u64 {
        self.sp
    }
    fn to_framehop_regs(&self) -> UnwindRegsNative {
        UnwindRegsNative::new(self.ra, self.sp, self.fp)
    }
}


#[cfg(target_os = "macos")]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[non_exhaustive]
pub enum AddModuleError {
    
    InvalidMachO,
    
    AlreadyAdded,
}

#[cfg(target_os = "macos")]
impl std::fmt::Display for AddModuleError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::InvalidMachO => f.write_str("the Mach-O image can't be parsed"),
            Self::AlreadyAdded => f.write_str("an image at this address was added already"),
        }
    }
}

#[cfg(target_os = "macos")]
impl std::error::Error for AddModuleError {}



#[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
fn first_load(module: &ListedModule) -> Option<(u64, u64)> {
    let endian = LittleEndian;
    module
        .phdrs
        .iter()
        .filter(|phdr| phdr.p_type.get(endian) == object::elf::PT_LOAD)
        .min_by_key(|phdr| phdr.p_vaddr.get(endian))
        .map(|phdr| {
            (
                module.addr + phdr.p_vaddr.get(endian),
                phdr.p_offset.get(endian),
            )
        })
}

impl std::fmt::Debug for Unwinder {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        let state = self.state();
        f.debug_struct("Unwinder")
            .field("modules", &state.all_modules.len())
            .field("code_ranges", &state.code_ranges.len())
            .finish_non_exhaustive()
    }
}

impl Default for Unwinder {
    fn default() -> Self {
        Self::new()
    }
}

impl Unwinder {
    
    
    #[must_use]
    pub fn new() -> Self {
        Self {
            current: SnapshotCell::new(Arc::new(Snapshot {
                framehop: UnwinderNative::new(),
            })),
            state: Mutex::new(State {
                framehop: UnwinderNative::new(),
                all_modules: HashMap::new(),
                code_ranges: HashSet::new(),
                #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
                elf: ElfModuleList::default(),
                retired: Vec::new(),
            }),
            #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
            refresh: Mutex::new(()),
            caches: CachePool::new(),
        }
    }

    
    
    
    
    
    
    
    
    
    #[must_use]
    pub fn walker(&self) -> Walker<'_> {
        let cache = self.caches.take();
        Walker {
            snapshot: self.current.load(),
            cache,
        }
    }

    fn state(&self) -> MutexGuard<'_, State> {
        self.state.lock().unwrap_or_else(PoisonError::into_inner)
    }

    
    fn publish(&self, state: &mut State) {
        let snapshot = Arc::new(Snapshot {
            framehop: state.framehop.clone(),
        });
        let old = self.current.replace(snapshot);
        state.retired.push(old);
        state.release_unused();
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    pub unsafe fn refresh_modules(&self) -> bool {
        let _refresh = self.refresh.lock().unwrap_or_else(PoisonError::into_inner);
        let version = {
            let mut state = self.state();
            state.release_unused();
            state.module_list_version()
        };
        let Some(scan) = (unsafe { scan_loaded_modules(version) }) else {
            return false;
        };
        let mut state = self.state();
        state.apply_module_scan(scan);
        self.publish(&mut state);
        true
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    #[cfg(target_os = "macos")]
    pub unsafe fn add_module_macho(&self, base_ptr: *const c_void) -> Result<(), AddModuleError> {
        let mut state = self.state();
        if state.all_modules.contains_key(&(base_ptr as usize)) {
            return Err(AddModuleError::AlreadyAdded);
        }
        let (module_data, module) =
            get_module_macho(base_ptr).map_err(|()| AddModuleError::InvalidMachO)?;
        state.add_module(module_data, module);
        self.publish(&mut state);
        Ok(())
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    #[cfg(target_os = "macos")]
    pub unsafe fn remove_module_macho(&self, base_ptr: *const c_void) {
        let mut state = self.state();
        let Some(LoadedModule {
            data: module_data,
            framehop_key,
            ..
        }) = state.all_modules.remove(&(base_ptr as usize))
        else {
            
            return;
        };
        state.framehop.remove_module(framehop_key);
        self.publish(&mut state);
        
        
        while !state.retired.is_empty() {
            std::thread::yield_now();
            state.release_unused();
        }
        
        let Some(inner_module_data) = Arc::into_inner(module_data) else {
            panic!(
                "Module data is still referenced after removing the module from framehop. \
                Either a reference leaked or remove_module did not find the module. \
                We cannot allow this because the module is about to be unloaded."
            );
        };
        let _ = inner_module_data;
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    #[must_use]
    pub fn add_code_range_with_eh_frame(
        &self,
        name: String,
        avma_range: std::ops::Range<u64>,
        eh_frame: Vec<u8>,
    ) -> bool {
        let Some(len) = avma_range.end.checked_sub(avma_range.start) else {
            return false;
        };
        if len == 0 || len > u64::from(u32::MAX) {
            return false;
        }
        let mut state = self.state();
        let _ = state.remove_code_range(avma_range.start);
        let eh_frame_len = eh_frame.len() as u64;
        let section_info = ExplicitModuleSectionInfo {
            base_svma: 0,
            text_svma: Some(0..len),
            eh_frame_svma: Some(len..len + eh_frame_len),
            eh_frame: Some(ModuleDataSlice::Owned(eh_frame.into())),
            text: None,
            stubs_svma: None,
            stub_helper_svma: None,
            got_svma: None,
            unwind_info: None,
            eh_frame_hdr_svma: None,
            eh_frame_hdr: None,
            debug_frame: None,
            text_segment_svma: None,
            text_segment: None,
            pdata: None,
            rdata_svma: None,
            rdata: None,
            xdata_svma: None,
            xdata: None,
        };
        let base_avma = avma_range.start;
        state.code_ranges.insert(base_avma);
        state
            .framehop
            .add_module(Module::new(name, avma_range, base_avma, section_info));
        self.publish(&mut state);
        true
    }

    
    
    
    
    
    #[must_use]
    pub fn remove_code_range(&self, start: u64) -> bool {
        let mut state = self.state();
        if !state.remove_code_range(start) {
            return false;
        }
        self.publish(&mut state);
        true
    }
}

impl State {
    
    
    
    fn release_unused(&mut self) {
        self.retired
            .retain(|snapshot| Arc::strong_count(snapshot) > 1);
    }

    fn remove_code_range(&mut self, start: u64) -> bool {
        if !self.code_ranges.remove(&start) {
            return false;
        }
        self.framehop.remove_module(start);
        true
    }

    fn add_module(&mut self, module_data: Arc<RawModuleData>, module: Module<ModuleDataSlice>) {
        let base_addr = module.base_avma() as usize;
        let loaded = LoadedModule {
            data: module_data,
            framehop_key: module.avma_range().start,
            #[cfg(all(
                test,
                any(target_os = "linux", target_os = "android", target_os = "freebsd")
            ))]
            name: String::new(),
        };
        let prev_val = self.all_modules.insert(base_addr, loaded);
        assert!(
            prev_val.is_none(),
            "The module at this address was added twice without being removed"
        );

        self.framehop.add_module(module);
    }

    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    fn module_list_version(&self) -> ModuleListVersion {
        
        let counters = if self.elf.retry_pending {
            None
        } else {
            self.elf.applied_counters
        };
        ModuleListVersion::new(counters, self.elf.applied_scan_time)
    }

    
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    fn apply_module_scan(&mut self, scan: ElfModuleScan) {
        let ElfModuleScan { scan, time } = scan;
        for identity in self.elf.identities.values_mut() {
            identity.seen_in_scan = false;
        }
        let mut new_modules = Vec::new();
        let mut new_bases = std::collections::HashSet::new();
        for module in scan.modules {
            let base = module.addr as usize;
            if new_bases.contains(&base) {
                
                continue;
            }
            if let Some(identity) = self.elf.identities.get_mut(&base) {
                if identity.matches(&module) {
                    identity.seen_in_scan = true;
                    continue;
                }
                
                self.remove_elf_module(base);
            }
            new_bases.insert(base);
            new_modules.push(module);
        }
        let unloaded: Vec<usize> = self
            .elf
            .identities
            .iter()
            .filter(|(_, identity)| !identity.seen_in_scan)
            .map(|(base, _)| *base)
            .collect();
        for base in unloaded {
            self.remove_elf_module(base);
        }

        let mut retry_pending = false;
        if !new_modules.is_empty() {
            let first_loads: Vec<(u64, u64)> = new_modules
                .iter()
                .map(|module| first_load(module).unwrap_or((u64::MAX, 0)))
                .collect();
            if let Ok(sources) = find_module_sources(&first_loads) {
                for (module, source) in new_modules.into_iter().zip(sources) {
                    let in_unwinder = match self.add_elf_module(&module, source) {
                        Ok(()) => true,
                        Err(MapError::Unsupported) => false,
                        Err(MapError::Transient) => {
                            retry_pending = true;
                            continue;
                        }
                    };
                    self.elf.identities.insert(
                        module.addr as usize,
                        ElfModuleIdentity {
                            phdrs_ptr: module.phdrs_ptr,
                            phdrs: module.phdrs,
                            in_unwinder,
                            seen_in_scan: true,
                        },
                    );
                }
            } else {
                retry_pending = true;
            }
        }
        self.elf.applied_counters = scan.counters;
        self.elf.applied_scan_time = time;
        self.elf.retry_pending = retry_pending;
    }

    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    fn add_elf_module(
        &mut self,
        module: &ListedModule,
        source: Option<ModuleSource>,
    ) -> Result<(), MapError> {
        let (data, loads) = match source {
            Some(ModuleSource::File(file)) => map_module_file(&file, &module.phdrs)?,
            
            
            Some(ModuleSource::Vdso) => unsafe { borrow_vdso(module.addr, &module.phdrs) }
                .map_err(|()| MapError::Unsupported)?,
            None => return Err(MapError::Unsupported),
        };
        let framehop_module = get_module_elf(module.addr, &module.phdrs, &data, &loads)
            .map_err(|()| MapError::Unsupported)?;
        self.add_module(data, framehop_module);
        #[cfg(test)]
        if let Some(loaded) = self.all_modules.get_mut(&(module.addr as usize)) {
            loaded.name.clone_from(&module.name);
        }
        Ok(())
    }

    
    
    #[cfg(any(target_os = "linux", target_os = "android", target_os = "freebsd"))]
    fn remove_elf_module(&mut self, base: usize) {
        let Some(identity) = self.elf.identities.remove(&base) else {
            return;
        };
        if identity.in_unwinder
            && let Some(module) = self.all_modules.remove(&base)
        {
            self.framehop.remove_module(module.framehop_key);
        }
    }
}

#[cfg(test)]
mod code_range_tests {
    use super::*;
    use gimli::write::{
        Address, CallFrameInstruction, CommonInformationEntry, EhFrame, EndianVec,
        FrameDescriptionEntry, FrameTable,
    };
    use std::sync::atomic::{AtomicBool, Ordering};

    #[cfg(target_arch = "aarch64")]
    const DWARF_FP: gimli::Register = gimli::AArch64::X29;
    #[cfg(target_arch = "aarch64")]
    const DWARF_SP: gimli::Register = gimli::AArch64::SP;
    #[cfg(target_arch = "aarch64")]
    const DWARF_RA: gimli::Register = gimli::AArch64::X30;
    #[cfg(target_arch = "x86_64")]
    const DWARF_FP: gimli::Register = gimli::X86_64::RBP;
    #[cfg(target_arch = "x86_64")]
    const DWARF_SP: gimli::Register = gimli::X86_64::RSP;
    #[cfg(target_arch = "x86_64")]
    const DWARF_RA: gimli::Register = gimli::X86_64::RA;
    #[cfg(target_arch = "riscv64")]
    const DWARF_FP: gimli::Register = gimli::RiscV::S0;
    #[cfg(target_arch = "riscv64")]
    const DWARF_SP: gimli::Register = gimli::RiscV::SP;
    #[cfg(target_arch = "riscv64")]
    const DWARF_RA: gimli::Register = gimli::RiscV::RA;
    #[cfg(target_arch = "loongarch64")]
    const DWARF_FP: gimli::Register = gimli::LoongArch::FP;
    #[cfg(target_arch = "loongarch64")]
    const DWARF_SP: gimli::Register = gimli::LoongArch::SP;
    #[cfg(target_arch = "loongarch64")]
    const DWARF_RA: gimli::Register = gimli::LoongArch::RA;
    #[cfg(target_arch = "mips64")]
    const DWARF_FP: gimli::Register = gimli::MIPS::FP;
    #[cfg(target_arch = "mips64")]
    const DWARF_SP: gimli::Register = gimli::MIPS::SP;
    #[cfg(target_arch = "mips64")]
    const DWARF_RA: gimli::Register = gimli::MIPS::RA;

    const CODE: std::ops::Range<u64> = 0x1000_0000..0x2000_0000;

    
    fn eh_frame(len: u64, instructions: &[CallFrameInstruction]) -> Vec<u8> {
        let encoding = gimli::Encoding {
            format: gimli::Format::Dwarf32,
            version: 1,
            address_size: 8,
        };
        let mut table = FrameTable::default();
        let mut cie = CommonInformationEntry::new(encoding, 1, -8, DWARF_RA);
        for instruction in instructions {
            cie.add_instruction(instruction.clone());
        }
        let cie_id = table.add_cie(cie);
        table.add_fde(
            cie_id,
            FrameDescriptionEntry::new(Address::Constant(0), len as u32),
        );
        let mut eh_frame = EhFrame(EndianVec::new(gimli::LittleEndian));
        table.write_eh_frame(&mut eh_frame).unwrap();
        eh_frame.0.into_vec()
    }

    fn walk(unwinder: &Unwinder, stack: &[usize], pc: u64, fp: u64) -> Vec<(u64, u64)> {
        walk_with(&mut unwinder.walker(), stack, pc, fp)
    }

    fn walk_with(walker: &mut Walker, stack: &[usize], pc: u64, fp: u64) -> Vec<(u64, u64)> {
        let sp = stack.as_ptr() as u64;
        #[cfg(not(target_arch = "x86_64"))]
        let regs = Regs::new(pc, 0xbad, sp, fp);
        #[cfg(target_arch = "x86_64")]
        let regs = Regs::new(pc, sp, fp);
        let mut pcs = [0usize; 16];
        let mut sps = [0usize; 16];
        let count = unsafe {
            walker.walk_stack_and_collect(&regs, stack.as_ptr_range(), &mut pcs, &mut sps)
        };
        (0..count).map(|i| (pcs[i] as u64, sps[i] as u64)).collect()
    }

    fn sp_relative_eh_frame() -> Vec<u8> {
        eh_frame(
            CODE.end - CODE.start,
            &[
                CallFrameInstruction::Cfa(DWARF_SP, 16),
                CallFrameInstruction::Offset(DWARF_RA, -8),
            ],
        )
    }

    #[test]
    fn frame_records_in_code_range() {
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            eh_frame(
                CODE.end - CODE.start,
                &[
                    CallFrameInstruction::Cfa(DWARF_FP, 16),
                    CallFrameInstruction::Offset(DWARF_FP, -16),
                    CallFrameInstruction::Offset(DWARF_RA, -8),
                ],
            ),
        ));
        let mut stack = vec![0usize; 16];
        let addr = |stack: &[usize], i: usize| (stack.as_ptr() as usize + i * 8) as u64;
        stack[4] = addr(&stack, 8) as usize;
        stack[5] = 0x1000_0200;
        stack[8] = addr(&stack, 12) as usize;
        stack[9] = 0x1000_0300;
        let frames = walk(&unwinder, &stack, 0x1000_0100, addr(&stack, 4));
        assert_eq!(
            frames,
            [
                (0x1000_0100, addr(&stack, 0)),
                (0x1000_0200, addr(&stack, 6)),
                (0x1000_0300, addr(&stack, 10)),
            ]
        );
    }

    
    
    fn sp_relative_walk_matches(frames: &[(u64, u64)], stack: &[usize], pc: u64, ra: u64) {
        let addr = |i: usize| (stack.as_ptr() as usize + i * 8) as u64;
        assert_eq!(frames[..2], [(pc, addr(0)), (ra, addr(2))]);
    }

    
    
    #[test]
    fn concurrent_walks_during_changes() {
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            sp_relative_eh_frame()
        ));
        let stop = AtomicBool::new(false);
        std::thread::scope(|scope| {
            scope.spawn(|| {
                let other = 0x3000_0000..0x3000_1000;
                let mut changes = 0u64;
                while !stop.load(Ordering::Relaxed) {
                    assert!(unwinder.add_code_range_with_eh_frame(
                        "other".to_string(),
                        other.clone(),
                        sp_relative_eh_frame()
                    ));
                    assert!(unwinder.remove_code_range(other.start));
                    changes += 1;
                }
                assert!(changes > 0);
            });
            let walkers: Vec<_> = (0..6u64)
                .map(|thread| {
                    let unwinder = &unwinder;
                    scope.spawn(move || {
                        let mut stack = vec![0usize; 8];
                        for i in 0..2000u64 {
                            let pc = 0x1000_0000 + ((i * 4 + thread) % 512) * 4;
                            stack[1] = 0x1000_2000 + i as usize;
                            let frames = walk(unwinder, &stack, pc, 0);
                            sp_relative_walk_matches(&frames, &stack, pc, 0x1000_2000 + i);
                        }
                    })
                })
                .collect();
            for walker in walkers {
                walker.join().unwrap();
            }
            stop.store(true, Ordering::Relaxed);
        });
        assert!(unwinder.state().retired.is_empty());
    }

    
    #[test]
    fn walker_keeps_its_module_list() {
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            sp_relative_eh_frame()
        ));
        let mut old_walker = unwinder.walker();
        assert!(unwinder.remove_code_range(CODE.start));
        let mut stack = vec![0usize; 8];
        stack[1] = 0x1000_0200;
        let frames = walk_with(&mut old_walker, &stack, 0x1000_0100, 0);
        sp_relative_walk_matches(&frames, &stack, 0x1000_0100, 0x1000_0200);
        let frames = walk(&unwinder, &stack, 0x1000_0100, 0);
        assert!(
            frames.iter().all(|(pc, _)| *pc != 0x1000_0200),
            "{frames:x?}"
        );

        
        
        assert_eq!(unwinder.state().retired.len(), 1);
        drop(old_walker);
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            sp_relative_eh_frame()
        ));
        assert!(unwinder.state().retired.is_empty());
    }

    
    #[test]
    fn more_walkers_than_pooled_caches() {
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            sp_relative_eh_frame()
        ));
        let mut walkers: Vec<Walker> = (0..CACHE_POOL_SIZE + 2)
            .map(|_| unwinder.walker())
            .collect();
        assert!(matches!(
            walkers[CACHE_POOL_SIZE].cache,
            WalkerCache::Owned(_)
        ));
        let mut stack = vec![0usize; 8];
        stack[1] = 0x1000_0200;
        for walker in &mut walkers {
            let frames = walk_with(walker, &stack, 0x1000_0100, 0);
            sp_relative_walk_matches(&frames, &stack, 0x1000_0100, 0x1000_0200);
        }
        drop(walkers);
        assert!(matches!(unwinder.walker().cache, WalkerCache::Pooled(_)));
    }

    #[test]
    fn code_range_uses_its_eh_frame() {
        
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            sp_relative_eh_frame()
        ));
        let mut stack = vec![0usize; 8];
        let addr = |stack: &[usize], i: usize| (stack.as_ptr() as usize + i * 8) as u64;
        stack[1] = 0x1000_0200;
        let frames = walk(&unwinder, &stack, 0x1000_0100, 0);
        assert_eq!(
            frames[..2],
            [
                (0x1000_0100, addr(&stack, 0)),
                (0x1000_0200, addr(&stack, 2))
            ]
        );
    }

    #[test]
    fn removed_code_range_is_not_used() {
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            sp_relative_eh_frame()
        ));
        assert!(unwinder.remove_code_range(CODE.start));
        assert!(!unwinder.remove_code_range(CODE.start));
        let mut stack = vec![0usize; 8];
        stack[1] = 0x1000_0200;
        
        let frames = walk(&unwinder, &stack, 0x1000_0100, 0);
        assert!(
            frames.iter().all(|(pc, _)| *pc != 0x1000_0200),
            "{frames:x?}"
        );
    }

    #[test]
    #[allow(clippy::reversed_empty_ranges)]
    fn invalid_code_ranges_are_rejected() {
        let unwinder = Unwinder::new();
        let eh_frame = sp_relative_eh_frame();
        assert!(!unwinder.add_code_range_with_eh_frame("empty".into(), 5..5, eh_frame.clone()));
        assert!(!unwinder.add_code_range_with_eh_frame("reversed".into(), 6..5, eh_frame.clone()));
        assert!(!unwinder.add_code_range_with_eh_frame("huge".into(), 0..(1 << 33), eh_frame));
    }

    #[test]
    fn reads_below_the_stack_end_the_walk() {
        
        let unwinder = Unwinder::new();
        assert!(unwinder.add_code_range_with_eh_frame(
            "jit".to_string(),
            CODE,
            eh_frame(
                CODE.end - CODE.start,
                &[
                    CallFrameInstruction::Cfa(DWARF_SP, -64),
                    CallFrameInstruction::Offset(DWARF_RA, -8),
                ],
            ),
        ));
        
        let stack = [0usize; 8];
        let frames = walk(&unwinder, &stack, 0x1000_0100, 0);
        assert!(frames.len() <= 2, "{frames:x?}");
    }

    #[test]
    fn empty_output_buffers() {
        let unwinder = Unwinder::new();
        let stack = [0usize; 8];
        #[cfg(not(target_arch = "x86_64"))]
        let regs = Regs::new(0x1000, 0, stack.as_ptr() as u64, 0);
        #[cfg(target_arch = "x86_64")]
        let regs = Regs::new(0x1000, stack.as_ptr() as u64, 0);
        let count = unsafe {
            unwinder
                .walker()
                .walk_stack_and_collect(&regs, stack.as_ptr_range(), &mut [], &mut [])
        };
        assert_eq!(count, 0);
    }
}

#[cfg(all(
    test,
    any(target_os = "linux", target_os = "android", target_os = "freebsd")
))]
mod elf_tests {
    use super::*;
    use std::ffi::{CString, c_char, c_int, c_void};
    use std::sync::atomic::{AtomicBool, Ordering};

    #[cfg_attr(any(target_os = "linux", target_os = "android"), link(name = "dl"))]
    unsafe extern "C" {
        fn dlopen(filename: *const c_char, flags: c_int) -> *mut c_void;
        fn dlclose(handle: *mut c_void) -> c_int;
    }
    const RTLD_NOW: c_int = 2;

    
    
    
    
    const TEST_LIBRARY_VAR: &str = "FRAMEHOP_UNLOAD_TEST_LIBRARY";
    const TEST_LIBRARY: &str = "libframehop_unload_test.so";

    fn test_library_path() -> Option<CString> {
        if let Ok(path) = std::env::var(TEST_LIBRARY_VAR) {
            Some(CString::new(path).unwrap())
        } else {
            eprintln!("{TEST_LIBRARY_VAR} is not set; skipping");
            None
        }
    }

    fn load_test_library(path: &CString) -> *mut c_void {
        let handle = unsafe { dlopen(path.as_ptr(), RTLD_NOW) };
        assert!(!handle.is_null(), "dlopen({path:?}) failed");
        handle
    }

    fn refresh(unwinder: &Unwinder) -> bool {
        unsafe { unwinder.refresh_modules() }
    }

    
    fn test_library_base(unwinder: &Unwinder) -> Option<usize> {
        unwinder
            .state()
            .all_modules
            .iter()
            .find(|(_, module)| module.name.ends_with(TEST_LIBRARY))
            .map(|(base, _)| *base)
    }

    
    
    fn loader_lists(name: &str) -> bool {
        let scan = unsafe { dynamic_linker::scan(None) }.unwrap();
        scan.modules
            .iter()
            .any(|module| module.name.ends_with(name))
    }

    
    fn read_all_module_data(unwinder: &Unwinder) -> u64 {
        let mut sum = 0u64;
        for module in unwinder.state().all_modules.values() {
            let data = module.data.slice(0, module.data.byte_len).unwrap();
            for chunk in data.chunks(4096) {
                sum = sum.wrapping_add(u64::from(unsafe {
                    std::ptr::read_volatile(chunk.as_ptr())
                }));
                sum = sum.wrapping_add(u64::from(chunk[chunk.len() - 1]));
            }
        }
        sum
    }

    #[test]
    fn scan_is_skipped_when_nothing_changed() {
        let unwinder = Unwinder::new();
        let start = std::time::Instant::now();
        assert!(refresh(&unwinder));
        eprintln!(
            "first refresh: {} modules in {:?}",
            unwinder.state().all_modules.len(),
            start.elapsed()
        );
        assert!(!unwinder.state().all_modules.is_empty());
        
        
        assert!(!refresh(&unwinder));
    }

    #[test]
    fn scan_without_counters_waits_between_scans() {
        let unwinder = Unwinder::new();
        assert!(refresh(&unwinder));
        let mut version = unwinder.state().module_list_version();
        version.has_counters = 0;
        assert!(unsafe { scan_loaded_modules(version) }.is_none());
        version.scan_time = 1;
        assert!(unsafe { scan_loaded_modules(version) }.is_some());
    }

    #[test]
    fn vdso_is_read_in_place() {
        let Some(vdso) = crate::elf_file::vdso_address() else {
            return;
        };
        let vdso = vdso as usize;
        let unwinder = Unwinder::new();
        refresh(&unwinder);
        assert!(
            unwinder
                .state()
                .all_modules
                .values()
                .any(|module| module.framehop_key as usize == vdso),
            "no vDSO module"
        );
    }

    #[test]
    fn stale_module_stays_readable_after_unload() {
        let Some(path) = test_library_path() else {
            return;
        };
        let unwinder = Unwinder::new();
        let handle = load_test_library(&path);
        refresh(&unwinder);
        let base = test_library_base(&unwinder).expect("test library not added");
        let walker = unwinder.walker();
        unsafe { dlclose(handle) };
        assert!(
            !loader_lists(TEST_LIBRARY),
            "dlclose didn't unload the library"
        );

        
        
        assert_eq!(test_library_base(&unwinder), Some(base));
        read_all_module_data(&unwinder);

        let start = std::time::Instant::now();
        assert!(refresh(&unwinder));
        eprintln!("refresh after one unload: {:?}", start.elapsed());
        assert_eq!(test_library_base(&unwinder), None);
        
        
        assert_eq!(unwinder.state().retired.len(), 1);
        drop(walker);
        let handle = load_test_library(&path);
        let start = std::time::Instant::now();
        assert!(refresh(&unwinder));
        eprintln!("refresh after one load: {:?}", start.elapsed());
        assert!(test_library_base(&unwinder).is_some());
        assert!(unwinder.state().retired.is_empty());
        unsafe { dlclose(handle) };
    }

    #[test]
    fn walks_own_stack() {
        #[inline(never)]
        fn walk(unwinder: &Unwinder, stack: Range<*const usize>) -> usize {
            let mut walker = unwinder.walker();
            #[cfg(target_arch = "aarch64")]
            let (sp, regs) = {
                let (pc, lr, sp, fp): (u64, u64, u64, u64);
                unsafe {
                    std::arch::asm!(
                        "adr {pc}, .", "mov {lr}, x30", "mov {sp}, sp", "mov {fp}, x29",
                        pc = out(reg) pc, lr = out(reg) lr, sp = out(reg) sp, fp = out(reg) fp,
                    );
                }
                (sp, Regs::new(pc, lr, sp, fp))
            };
            #[cfg(target_arch = "x86_64")]
            let (sp, regs) = {
                let (ip, sp, bp): (u64, u64, u64);
                unsafe {
                    std::arch::asm!(
                        "lea {ip}, [rip]", "mov {sp}, rsp", "mov {bp}, rbp",
                        ip = out(reg) ip, sp = out(reg) sp, bp = out(reg) bp,
                    );
                }
                (sp, Regs::new(ip, sp, bp))
            };
            #[cfg(target_arch = "riscv64")]
            let (sp, regs) = {
                let (pc, ra, sp, fp): (u64, u64, u64, u64);
                unsafe {
                    std::arch::asm!(
                        "auipc {pc}, 0", "mv {ra}, ra", "mv {sp}, sp", "mv {fp}, s0",
                        pc = out(reg) pc, ra = out(reg) ra, sp = out(reg) sp, fp = out(reg) fp,
                    );
                }
                (sp, Regs::new(pc, ra, sp, fp))
            };
            #[cfg(target_arch = "loongarch64")]
            let (sp, regs) = {
                let (pc, ra, sp, fp): (u64, u64, u64, u64);
                unsafe {
                    std::arch::asm!(
                        "pcaddi {pc}, 0", "move {ra}, $ra", "move {sp}, $sp", "move {fp}, $fp",
                        pc = out(reg) pc, ra = out(reg) ra, sp = out(reg) sp, fp = out(reg) fp,
                    );
                }
                (sp, Regs::new(pc, ra, sp, fp))
            };
            #[cfg(target_arch = "mips64")]
            let (sp, regs) = {
                let (pc, ra, sp, fp): (u64, u64, u64, u64);
                
                
                unsafe {
                    std::arch::asm!(
                        ".set push", ".set noreorder",
                        "move {ra}, $ra", "move {sp}, $sp", "move {fp}, $fp",
                        "bal 2f", "nop", "2:", "move {pc}, $ra", "move $ra, {ra}",
                        ".set pop",
                        pc = out(reg) pc, ra = out(reg) ra, sp = out(reg) sp, fp = out(reg) fp,
                    );
                }
                (sp, Regs::new(pc, ra, sp, fp))
            };
            let stack = stack
                .start
                .wrapping_byte_add(sp as usize - stack.start as usize)
                ..stack.end;
            
            let mut pcs = [0usize; 64];
            let mut sps = [0usize; 64];
            unsafe { walker.walk_stack_and_collect(&regs, stack, &mut pcs, &mut sps) }
        }

        
        let marker = 0u64;
        let here = (&raw const marker) as usize & !7;
        let stack = (here - 0x4000) as *const usize..(here + 0x4000) as *const usize;

        let unwinder = Unwinder::new();
        refresh(&unwinder);
        let depth = walk(&unwinder, stack);
        assert!(depth >= 4, "only {depth} frames");
    }

    #[test]
    fn concurrent_unloads_never_leave_unreadable_modules() {
        let Some(path) = test_library_path() else {
            return;
        };
        let stop = Arc::new(AtomicBool::new(false));
        let churn = {
            let stop = Arc::clone(&stop);
            std::thread::spawn(move || {
                let mut cycles = 0u64;
                
                
                
                let pause = std::time::Duration::from_micros(50);
                while !stop.load(Ordering::Relaxed) {
                    let handle = load_test_library(&path);
                    std::thread::sleep(pause);
                    unsafe { dlclose(handle) };
                    std::thread::sleep(pause);
                    cycles += 1;
                }
                cycles
            })
        };

        let unwinder = Unwinder::new();
        let (mut seen_loaded, mut seen_unloaded) = (0, 0);
        let deadline = std::time::Instant::now() + std::time::Duration::from_secs(5);
        while std::time::Instant::now() < deadline {
            refresh(&unwinder);
            
            
            read_all_module_data(&unwinder);
            if test_library_base(&unwinder).is_some() {
                seen_loaded += 1;
            } else {
                seen_unloaded += 1;
            }
        }
        stop.store(true, Ordering::Relaxed);
        let cycles = churn.join().unwrap();
        eprintln!(
            "{cycles} load cycles, {seen_loaded} refreshes saw the library, {seen_unloaded} didn't"
        );
        assert!(cycles > 0 && seen_loaded > 0 && seen_unloaded > 0);
    }
}

#[cfg(all(test, target_os = "macos"))]
mod macho_tests {
    use super::*;
    use std::sync::atomic::{AtomicBool, Ordering};

    unsafe extern "C" {
        fn _dyld_get_image_header(image_index: u32) -> *const c_void;
    }

    
    
    #[test]
    fn add_all_loaded_images() {
        unsafe extern "C" {
            fn _dyld_image_count() -> u32;
        }
        let unwinder = Unwinder::new();
        let count = unsafe { _dyld_image_count() };
        let start = std::time::Instant::now();
        for i in 0..count {
            let _ = unsafe { unwinder.add_module_macho(_dyld_get_image_header(i)) };
        }
        eprintln!(
            "added {} of {count} images in {:?}",
            unwinder.state().all_modules.len(),
            start.elapsed()
        );
    }

    
    
    #[test]
    fn remove_waits_for_older_walkers() {
        let unwinder = Unwinder::new();
        let header = unsafe { _dyld_get_image_header(0) };
        unsafe { unwinder.add_module_macho(header) }.unwrap();
        let walker = unwinder.walker();
        let removed = AtomicBool::new(false);
        let header_addr = header as usize;
        std::thread::scope(|scope| {
            scope.spawn(|| {
                unsafe { unwinder.remove_module_macho(header_addr as *const c_void) };
                removed.store(true, Ordering::SeqCst);
            });
            std::thread::sleep(std::time::Duration::from_millis(100));
            assert!(!removed.load(Ordering::SeqCst));
            
            let newer = unwinder.walker();
            drop(walker);
            while !removed.load(Ordering::SeqCst) {
                std::thread::yield_now();
            }
            drop(newer);
        });
        assert!(unwinder.state().all_modules.is_empty());
    }
}
