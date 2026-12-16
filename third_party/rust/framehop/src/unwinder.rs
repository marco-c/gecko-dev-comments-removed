use alloc::string::String;
use alloc::sync::Arc;
use alloc::vec::Vec;
use gimli::{EndianSlice, LittleEndian};

use crate::arch::{Arch, ArchRules};
use crate::cache::{AllocationPolicy, Cache};
use crate::dwarf::{DwarfCfiIndex, DwarfUnwinder, DwarfUnwinding, UnwindSectionType};
use crate::error::{Error, UnwinderError};
use crate::instruction_analysis::InstructionAnalysis;

#[cfg(feature = "macho")]
use crate::macho::{
    CompactUnwindInfoUnwinder, CompactUnwindInfoUnwinding, CuiUnwindResult, TextBytes,
};
#[cfg(feature = "pe")]
use crate::pe::{DataAtRvaRange, PeUnwinding};
use crate::rule_cache::CacheResult;
use crate::unwind_result::UnwindResult;
use crate::unwind_rule::UnwindRule;
use crate::FrameAddress;

use core::marker::PhantomData;
use core::ops::{Deref, Range};
use core::sync::atomic::Ordering;
















pub struct UnwindIterator<'a, A: Arch, D, P: AllocationPolicy, F: FnMut(u64) -> Result<u64, ()>> {
    unwinder: &'a Unwinder<A, D>,
    state: UnwindIteratorState,
    regs: A::UnwindRegs,
    cache: &'a mut Cache<A, P>,
    read_stack: &'a mut F,
    interrupted_frames: usize,
}



const MAX_INTERRUPTED_FRAMES: usize = 64;

enum UnwindIteratorState {
    Initial(u64),
    Unwinding(FrameAddress),
    Done,
}

impl<'a, A, D, P, F> UnwindIterator<'a, A, D, P, F>
where
    A: Arch,
    D: Deref<Target = [u8]>,
    P: AllocationPolicy,
    F: FnMut(u64) -> Result<u64, ()>,
{
    fn new(
        unwinder: &'a Unwinder<A, D>,
        pc: u64,
        regs: A::UnwindRegs,
        cache: &'a mut Cache<A, P>,
        read_stack: &'a mut F,
    ) -> Self {
        Self {
            unwinder,
            state: UnwindIteratorState::Initial(pc),
            regs,
            cache,
            read_stack,
            interrupted_frames: 0,
        }
    }
}

impl<A, D, P, F> UnwindIterator<'_, A, D, P, F>
where
    A: Arch,
    D: Deref<Target = [u8]>,
    P: AllocationPolicy,
    F: FnMut(u64) -> Result<u64, ()>,
{
    
    
    
    
    
    
    
    
    
    
    #[allow(clippy::should_implement_trait)]
    pub fn next(&mut self) -> Result<Option<FrameAddress>, Error> {
        let next = match self.state {
            UnwindIteratorState::Initial(pc) => {
                self.state = UnwindIteratorState::Unwinding(FrameAddress::InstructionPointer(pc));
                return Ok(Some(FrameAddress::InstructionPointer(pc)));
            }
            UnwindIteratorState::Unwinding(address) => {
                self.unwinder
                    .unwind_frame(address, &mut self.regs, self.cache, self.read_stack)?
            }
            UnwindIteratorState::Done => return Ok(None),
        };
        match next {
            Some(address) => {
                if !address.is_return_address() {
                    if self.interrupted_frames == MAX_INTERRUPTED_FRAMES {
                        self.state = UnwindIteratorState::Done;
                        return Err(Error::TooManyInterruptedFrames);
                    }
                    self.interrupted_frames += 1;
                }
                self.state = UnwindIteratorState::Unwinding(address);
                Ok(Some(address))
            }
            None => {
                self.state = UnwindIteratorState::Done;
                Ok(None)
            }
        }
    }
}

impl<A: Arch, D, P: AllocationPolicy, F: FnMut(u64) -> Result<u64, ()>>
    UnwindIterator<'_, A, D, P, F>
{
    
    
    pub fn regs(&self) -> &A::UnwindRegs {
        &self.regs
    }
}







#[cfg(target_has_atomic = "64")]
type CacheKeyCounter = core::sync::atomic::AtomicU64;
#[cfg(not(target_has_atomic = "64"))]
type CacheKeyCounter = core::sync::atomic::AtomicU32;

static GLOBAL_MODULE_CACHE_KEYS: CacheKeyCounter = CacheKeyCounter::new(0);







const FIRST_FRAME_KEY_BIT: u64 = 1 << 63;

fn next_global_module_cache_key() -> u64 {
    next_module_cache_key(&GLOBAL_MODULE_CACHE_KEYS)
}


#[allow(clippy::useless_conversion)]
fn next_module_cache_key(counter: &CacheKeyCounter) -> u64 {
    let mut key = counter.load(Ordering::Relaxed);
    loop {
        assert!(
            u64::from(key) < FIRST_FRAME_KEY_BIT,
            "module cache keys exhausted"
        );
        let next = key.checked_add(1).expect("module cache keys exhausted");
        match counter.compare_exchange_weak(key, next, Ordering::Relaxed, Ordering::Relaxed) {
            Ok(_) => return key.into(),
            Err(current) => key = current,
        }
    }
}



#[inline(always)]
fn to_return_address(return_address: Option<u64>) -> Result<Option<FrameAddress>, Error> {
    return_address
        .map(|address| FrameAddress::from_return_address(address).ok_or(Error::ReturnAddressIsNull))
        .transpose()
}

cfg_if::cfg_if! {
    if #[cfg(all(feature = "macho", feature = "pe"))] {
        pub trait Unwinding:
            ArchRules + DwarfUnwinding + InstructionAnalysis + CompactUnwindInfoUnwinding + PeUnwinding {}
        impl<T: ArchRules + DwarfUnwinding + InstructionAnalysis + CompactUnwindInfoUnwinding + PeUnwinding>
            Unwinding for T {}
    } else if #[cfg(feature = "macho")] {
        pub trait Unwinding:
            ArchRules + DwarfUnwinding + InstructionAnalysis + CompactUnwindInfoUnwinding {}
        impl<T: ArchRules + DwarfUnwinding + InstructionAnalysis + CompactUnwindInfoUnwinding> Unwinding for T {}
    } else if #[cfg(feature = "pe")] {
        pub trait Unwinding:
            ArchRules + DwarfUnwinding + InstructionAnalysis  + PeUnwinding {}
        impl<T: ArchRules + DwarfUnwinding + InstructionAnalysis + PeUnwinding> Unwinding for T {}
    } else {
        pub trait Unwinding: ArchRules + DwarfUnwinding + InstructionAnalysis {}
        impl<T: ArchRules + DwarfUnwinding + InstructionAnalysis> Unwinding for T {}
    }
}














pub struct Unwinder<A, D> {
    
    modules: Vec<Module<D>>,
    
    
    
    module_starts: Vec<u64>,
    _arch: PhantomData<A>,
}

impl<A, D> Default for Unwinder<A, D> {
    fn default() -> Self {
        Self::new()
    }
}

impl<A, D> Clone for Unwinder<A, D> {
    fn clone(&self) -> Self {
        Self {
            modules: self.modules.clone(),
            module_starts: self.module_starts.clone(),
            _arch: PhantomData,
        }
    }
}

impl<A, D> Unwinder<A, D> {
    
    pub fn new() -> Self {
        Self {
            modules: Vec::new(),
            module_starts: Vec::new(),
            _arch: PhantomData,
        }
    }
}

impl<A: Arch, D: Deref<Target = [u8]>> Unwinder<A, D> {
    
    
    
    
    pub fn add_module(&mut self, module: Module<D>) {
        let start = module.avma_range.start;
        let insertion_index = match self.module_starts.binary_search(&start) {
            Ok(i) => i, 
            Err(i) => i,
        };
        
        self.modules.reserve(1);
        self.module_starts.reserve(1);
        self.modules.insert(insertion_index, module);
        self.module_starts.insert(insertion_index, start);
    }

    
    
    
    pub fn remove_module(&mut self, module_address_range_start: u64) {
        if let Ok(index) = self
            .module_starts
            .binary_search(&module_address_range_start)
        {
            self.module_starts.remove(index);
            
            self.modules.remove(index);
        };
    }

    
    
    
    
    
    
    pub fn max_known_code_address(&self) -> u64 {
        self.modules.last().map_or(0, |m| m.avma_range.end)
    }

    
    
    
    
    
    
    
    pub fn is_address_in_module(&self, address: u64) -> bool {
        self.find_module_for_address(address).is_some()
    }

    
    pub fn iter_frames<'a, P: AllocationPolicy, F>(
        &'a self,
        pc: u64,
        regs: A::UnwindRegs,
        cache: &'a mut Cache<A, P>,
        read_stack: &'a mut F,
    ) -> UnwindIterator<'a, A, D, P, F>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        UnwindIterator::new(self, pc, regs, cache, read_stack)
    }

    fn find_module_for_address(&self, address: u64) -> Option<(&Module<D>, u32)> {
        
        
        let index = self
            .module_starts
            .partition_point(|&start| start <= address)
            .checked_sub(1)?;
        let module = &self.modules[index];
        Some((module, module.relative_address(address)?))
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    pub fn unwind_frame<P: AllocationPolicy, F>(
        &self,
        address: FrameAddress,
        regs: &mut A::UnwindRegs,
        cache: &mut Cache<A, P>,
        read_stack: &mut F,
    ) -> Result<Option<FrameAddress>, Error>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        let module = self.find_module_for_address(address.address_for_lookup());
        Self::unwind_frame_in_module(module, address, regs, cache, read_stack)
    }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    pub fn unwind_frame_with_module<P: AllocationPolicy, F>(
        module: Option<&Module<D>>,
        address: FrameAddress,
        regs: &mut A::UnwindRegs,
        cache: &mut Cache<A, P>,
        read_stack: &mut F,
    ) -> Result<Option<FrameAddress>, Error>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        let lookup_address = address.address_for_lookup();
        let module = module.and_then(|m| Some((m, m.relative_address(lookup_address)?)));
        Self::unwind_frame_in_module(module, address, regs, cache, read_stack)
    }

    
    
    fn unwind_frame_in_module<P: AllocationPolicy, F>(
        module: Option<(&Module<D>, u32)>,
        address: FrameAddress,
        regs: &mut A::UnwindRegs,
        cache: &mut Cache<A, P>,
        read_stack: &mut F,
    ) -> Result<Option<FrameAddress>, Error>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        let lookup_address = address.address_for_lookup();
        let is_first_frame = !address.is_return_address();
        let Some((module, relative_lookup_address)) = module else {
            
            
            let return_address = A::UnwindRule::fallback_rule().exec(
                &cache.shared.rule_table,
                is_first_frame,
                regs,
                read_stack,
            )?;
            return to_return_address(return_address);
        };
        
        
        let cache_key = module.cache_key | (u64::from(is_first_frame) * FIRST_FRAME_KEY_BIT);
        let shared = &cache.shared;
        let stats = &mut cache.local.stats;
        let cache_handle = match shared.rule_cache.lookup(lookup_address, cache_key, stats) {
            CacheResult::Hit(unwind_rule) => {
                let return_address =
                    unwind_rule.exec(&shared.rule_table, is_first_frame, regs, read_stack)?;
                return to_return_address(return_address);
            }
            CacheResult::Miss(handle) => handle,
        };

        let unwind_rule = match Self::unwind_frame_impl(
            module,
            address,
            relative_lookup_address,
            regs,
            cache,
            read_stack,
        ) {
            Ok(UnwindResult::ExecRule(rule)) => rule,
            Ok(UnwindResult::ExecRuleUncached(rule)) => {
                let return_address =
                    rule.exec(&cache.shared.rule_table, is_first_frame, regs, read_stack)?;
                return to_return_address(return_address);
            }
            Ok(UnwindResult::Uncacheable(return_address)) => {
                return to_return_address(Some(return_address))
            }
            Ok(UnwindResult::UncacheableError(err)) => return Err(err),
            Ok(UnwindResult::Interrupted(address)) => {
                return Ok(Some(FrameAddress::InstructionPointer(address)))
            }
            
            
            Err(err) if err.depends_on_walk() => {
                let return_address = A::UnwindRule::fallback_rule().exec(
                    &cache.shared.rule_table,
                    is_first_frame,
                    regs,
                    read_stack,
                )?;
                return to_return_address(return_address);
            }
            Err(_err) => {
                
                A::UnwindRule::fallback_rule()
            }
        };
        cache.shared.rule_cache.insert(cache_handle, unwind_rule);
        let return_address =
            unwind_rule.exec(&cache.shared.rule_table, is_first_frame, regs, read_stack)?;
        to_return_address(return_address)
    }

    fn unwind_frame_impl<P: AllocationPolicy, F>(
        module: &Module<D>,
        address: FrameAddress,
        rel_lookup_address: u32,
        regs: &mut A::UnwindRegs,
        cache: &mut Cache<A, P>,
        read_stack: &mut F,
    ) -> Result<UnwindResult<A::UnwindRule>, UnwinderError>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        let is_first_frame = !address.is_return_address();
        let unwind_result = match &*module.unwind_data {
            #[cfg(feature = "macho")]
            ModuleUnwindDataInternal::CompactUnwindInfoAndEhFrame {
                unwind_info,
                eh_frame,
                stubs_svma: stubs,
                stub_helper_svma: stub_helper,
                base_addresses,
                text_data,
            } => {
                
                let text_bytes = text_data.as_ref().and_then(|data| {
                    let offset_from_base =
                        u32::try_from(data.svma_range.start.checked_sub(module.base_svma)?).ok()?;
                    Some(TextBytes::new(offset_from_base, &data.bytes[..]))
                });
                let stubs_range = if let Some(stubs_range) = stubs {
                    (
                        (stubs_range.start - module.base_svma) as u32,
                        (stubs_range.end - module.base_svma) as u32,
                    )
                } else {
                    (0, 0)
                };
                let stub_helper_range = if let Some(stub_helper_range) = stub_helper {
                    (
                        (stub_helper_range.start - module.base_svma) as u32,
                        (stub_helper_range.end - module.base_svma) as u32,
                    )
                } else {
                    (0, 0)
                };
                let mut unwinder = CompactUnwindInfoUnwinder::<A>::new(
                    &unwind_info[..],
                    text_bytes,
                    stubs_range,
                    stub_helper_range,
                );

                let unwind_result = unwinder.unwind_frame(rel_lookup_address, is_first_frame)?;
                match unwind_result {
                    CuiUnwindResult::ExecRule(rule) => UnwindResult::ExecRule(rule),
                    CuiUnwindResult::NeedDwarf(fde_offset) => {
                        let eh_frame_data =
                            eh_frame.as_deref().ok_or(UnwinderError::NoDwarfData)?;
                        let mut dwarf_unwinder = DwarfUnwinder::<_, A, _>::new(
                            EndianSlice::new(eh_frame_data, LittleEndian),
                            UnwindSectionType::EhFrame,
                            None,
                            &mut cache.local.gimli_unwind_context,
                            &cache.shared.rule_table,
                            base_addresses.clone(),
                            module.base_svma,
                        );
                        dwarf_unwinder.unwind_frame_with_fde::<_, P::GimliEvaluationStorage<_>>(
                            regs,
                            is_first_frame,
                            rel_lookup_address,
                            fde_offset,
                            read_stack,
                        )?
                    }
                }
            }
            ModuleUnwindDataInternal::EhFrameHdrAndEhFrame {
                eh_frame_hdr,
                eh_frame,
                base_addresses,
            } => {
                let eh_frame_hdr_data = &eh_frame_hdr[..];
                let mut dwarf_unwinder = DwarfUnwinder::<_, A, _>::new(
                    EndianSlice::new(eh_frame, LittleEndian),
                    UnwindSectionType::EhFrame,
                    Some(eh_frame_hdr_data),
                    &mut cache.local.gimli_unwind_context,
                    &cache.shared.rule_table,
                    base_addresses.clone(),
                    module.base_svma,
                );
                let fde_offset = dwarf_unwinder
                    .get_fde_offset_for_relative_address(rel_lookup_address)
                    .ok_or(UnwinderError::EhFrameHdrCouldNotFindAddress)?;
                dwarf_unwinder.unwind_frame_with_fde::<_, P::GimliEvaluationStorage<_>>(
                    regs,
                    is_first_frame,
                    rel_lookup_address,
                    fde_offset,
                    read_stack,
                )?
            }
            ModuleUnwindDataInternal::DwarfCfiIndexAndEhFrame {
                index,
                eh_frame,
                base_addresses,
            } => {
                let mut dwarf_unwinder = DwarfUnwinder::<_, A, _>::new(
                    EndianSlice::new(eh_frame, LittleEndian),
                    UnwindSectionType::EhFrame,
                    None,
                    &mut cache.local.gimli_unwind_context,
                    &cache.shared.rule_table,
                    base_addresses.clone(),
                    module.base_svma,
                );
                let fde_offset = index
                    .fde_offset_for_relative_address(rel_lookup_address)
                    .ok_or(UnwinderError::DwarfCfiIndexCouldNotFindAddress)?;
                dwarf_unwinder.unwind_frame_with_fde::<_, P::GimliEvaluationStorage<_>>(
                    regs,
                    is_first_frame,
                    rel_lookup_address,
                    fde_offset,
                    read_stack,
                )?
            }
            ModuleUnwindDataInternal::DwarfCfiIndexAndDebugFrame {
                index,
                debug_frame,
                base_addresses,
            } => {
                let mut dwarf_unwinder = DwarfUnwinder::<_, A, _>::new(
                    EndianSlice::new(debug_frame, LittleEndian),
                    UnwindSectionType::DebugFrame,
                    None,
                    &mut cache.local.gimli_unwind_context,
                    &cache.shared.rule_table,
                    base_addresses.clone(),
                    module.base_svma,
                );
                let fde_offset = index
                    .fde_offset_for_relative_address(rel_lookup_address)
                    .ok_or(UnwinderError::DwarfCfiIndexCouldNotFindAddress)?;
                dwarf_unwinder.unwind_frame_with_fde::<_, P::GimliEvaluationStorage<_>>(
                    regs,
                    is_first_frame,
                    rel_lookup_address,
                    fde_offset,
                    read_stack,
                )?
            }
            #[cfg(feature = "pe")]
            ModuleUnwindDataInternal::PeUnwindInfo {
                pdata,
                rdata,
                xdata,
                text,
            } => <A as PeUnwinding>::unwind_frame(
                crate::pe::PeSections {
                    pdata,
                    rdata: rdata.as_ref(),
                    xdata: xdata.as_ref(),
                    text: text.as_ref(),
                },
                rel_lookup_address,
                regs,
                is_first_frame,
                read_stack,
            )?,
            ModuleUnwindDataInternal::None => return Err(UnwinderError::NoModuleUnwindData),
        };
        Ok(unwind_result)
    }
}













enum ModuleUnwindDataInternal<D> {
    
    
    
    #[cfg(feature = "macho")]
    CompactUnwindInfoAndEhFrame {
        unwind_info: D,
        eh_frame: Option<D>,
        stubs_svma: Option<Range<u64>>,
        stub_helper_svma: Option<Range<u64>>,
        base_addresses: crate::dwarf::BaseAddresses,
        text_data: Option<TextByteData<D>>,
    },
    
    
    EhFrameHdrAndEhFrame {
        eh_frame_hdr: D,
        eh_frame: D,
        base_addresses: crate::dwarf::BaseAddresses,
    },
    
    
    
    DwarfCfiIndexAndEhFrame {
        index: DwarfCfiIndex,
        eh_frame: D,
        base_addresses: crate::dwarf::BaseAddresses,
    },
    
    
    
    DwarfCfiIndexAndDebugFrame {
        index: DwarfCfiIndex,
        debug_frame: D,
        base_addresses: crate::dwarf::BaseAddresses,
    },
    
    #[cfg(feature = "pe")]
    PeUnwindInfo {
        pdata: D,
        rdata: Option<DataAtRvaRange<D>>,
        xdata: Option<DataAtRvaRange<D>>,
        text: Option<DataAtRvaRange<D>>,
    },
    
    
    None,
}

impl<D: Deref<Target = [u8]>> ModuleUnwindDataInternal<D> {
    fn new(section_info: &mut impl ModuleSectionInfo<D>) -> Self {
        use crate::dwarf::base_addresses_for_sections;

        #[cfg(feature = "macho")]
        if let Some(unwind_info) = section_info.section_data(b"__unwind_info") {
            let eh_frame = section_info.section_data(b"__eh_frame");
            let stubs = section_info.section_svma_range(b"__stubs");
            let stub_helper = section_info.section_svma_range(b"__stub_helper");
            
            
            
            
            
            
            let text_data = if let (Some(bytes), Some(svma_range)) = (
                section_info.segment_data(b"__TEXT"),
                section_info.segment_svma_range(b"__TEXT"),
            ) {
                Some(TextByteData { bytes, svma_range })
            } else if let (Some(bytes), Some(svma_range)) = (
                section_info.section_data(b"__text"),
                section_info.section_svma_range(b"__text"),
            ) {
                Some(TextByteData { bytes, svma_range })
            } else {
                None
            };
            return ModuleUnwindDataInternal::CompactUnwindInfoAndEhFrame {
                unwind_info,
                eh_frame,
                stubs_svma: stubs,
                stub_helper_svma: stub_helper,
                base_addresses: base_addresses_for_sections(section_info),
                text_data,
            };
        }

        #[cfg(feature = "pe")]
        if let Some(pdata) = section_info.section_data(b".pdata") {
            let mut range_and_data = |name| {
                let rva_range = section_info.section_svma_range(name).and_then(|range| {
                    Some(Range {
                        start: (range.start - section_info.base_svma()).try_into().ok()?,
                        end: (range.end - section_info.base_svma()).try_into().ok()?,
                    })
                })?;
                let data = section_info.section_data(name)?;
                Some(DataAtRvaRange { data, rva_range })
            };
            return ModuleUnwindDataInternal::PeUnwindInfo {
                pdata,
                rdata: range_and_data(b".rdata"),
                xdata: range_and_data(b".xdata"),
                text: range_and_data(b".text"),
            };
        }

        if let Some(eh_frame) = section_info
            .section_data(b".eh_frame")
            .or_else(|| section_info.section_data(b"__eh_frame"))
        {
            if let Some(eh_frame_hdr) = section_info
                .section_data(b".eh_frame_hdr")
                .or_else(|| section_info.section_data(b"__eh_frame_hdr"))
            {
                ModuleUnwindDataInternal::EhFrameHdrAndEhFrame {
                    eh_frame_hdr,
                    eh_frame,
                    base_addresses: base_addresses_for_sections(section_info),
                }
            } else {
                match DwarfCfiIndex::try_new_eh_frame(&eh_frame, section_info) {
                    Ok(index) => ModuleUnwindDataInternal::DwarfCfiIndexAndEhFrame {
                        index,
                        eh_frame,
                        base_addresses: base_addresses_for_sections(section_info),
                    },
                    Err(_) => ModuleUnwindDataInternal::None,
                }
            }
        } else if let Some(debug_frame) = section_info.section_data(b".debug_frame") {
            match DwarfCfiIndex::try_new_debug_frame(&debug_frame, section_info) {
                Ok(index) => ModuleUnwindDataInternal::DwarfCfiIndexAndDebugFrame {
                    index,
                    debug_frame,
                    base_addresses: base_addresses_for_sections(section_info),
                },
                Err(_) => ModuleUnwindDataInternal::None,
            }
        } else {
            ModuleUnwindDataInternal::None
        }
    }
}


















#[cfg(feature = "macho")]
struct TextByteData<D> {
    pub bytes: D,
    pub svma_range: Range<u64>,
}




















pub struct Module<D> {
    
    #[allow(unused)]
    name: String,
    
    avma_range: Range<u64>,
    
    
    base_avma: u64,
    
    base_svma: u64,
    
    unwind_data: Arc<ModuleUnwindDataInternal<D>>,
    
    
    cache_key: u64,
}

impl<D> Clone for Module<D> {
    fn clone(&self) -> Self {
        Self {
            name: self.name.clone(),
            avma_range: self.avma_range.clone(),
            base_avma: self.base_avma,
            base_svma: self.base_svma,
            unwind_data: self.unwind_data.clone(),
            cache_key: self.cache_key,
        }
    }
}












pub trait ModuleSectionInfo<D> {
    
    
    
    
    
    
    fn base_svma(&self) -> u64;

    
    fn section_svma_range(&mut self, name: &[u8]) -> Option<Range<u64>>;

    
    fn section_data(&mut self, name: &[u8]) -> Option<D>;

    
    fn segment_svma_range(&mut self, _name: &[u8]) -> Option<Range<u64>> {
        None
    }

    
    fn segment_data(&mut self, _name: &[u8]) -> Option<D> {
        None
    }
}












#[derive(Clone, Debug, Default, PartialEq, Eq)]
pub struct ExplicitModuleSectionInfo<D> {
    
    
    
    
    pub base_svma: u64,
    
    
    
    
    
    pub text_svma: Option<Range<u64>>,
    
    
    
    
    pub text: Option<D>,
    
    
    
    
    
    
    
    pub stubs_svma: Option<Range<u64>>,
    
    
    
    
    
    
    
    
    pub stub_helper_svma: Option<Range<u64>>,
    
    
    pub got_svma: Option<Range<u64>>,
    
    pub unwind_info: Option<D>,
    
    
    pub eh_frame_svma: Option<Range<u64>>,
    
    
    pub eh_frame: Option<D>,
    
    
    pub eh_frame_hdr_svma: Option<Range<u64>>,
    
    
    pub eh_frame_hdr: Option<D>,
    
    pub debug_frame: Option<D>,
    
    pub text_segment_svma: Option<Range<u64>>,
    
    pub text_segment: Option<D>,
    
    
    pub pdata: Option<D>,
    
    pub rdata_svma: Option<Range<u64>>,
    
    
    pub rdata: Option<D>,
    
    pub xdata_svma: Option<Range<u64>>,
    
    
    pub xdata: Option<D>,
}

impl<D> ModuleSectionInfo<D> for ExplicitModuleSectionInfo<D>
where
    D: Deref<Target = [u8]>,
{
    fn base_svma(&self) -> u64 {
        self.base_svma
    }

    fn section_svma_range(&mut self, name: &[u8]) -> Option<Range<u64>> {
        match name {
            b"__text" | b".text" => self.text_svma.clone(),
            b"__stubs" => self.stubs_svma.clone(),
            b"__stub_helper" => self.stub_helper_svma.clone(),
            b"__eh_frame" | b".eh_frame" => self.eh_frame_svma.clone(),
            b"__eh_frame_hdr" | b".eh_frame_hdr" => self.eh_frame_hdr_svma.clone(),
            b"__got" | b".got" => self.got_svma.clone(),
            b".rdata" => self.rdata_svma.clone(),
            b".xdata" => self.xdata_svma.clone(),
            _ => None,
        }
    }
    fn section_data(&mut self, name: &[u8]) -> Option<D> {
        match name {
            b"__text" | b".text" => self.text.take(),
            b"__unwind_info" => self.unwind_info.take(),
            b"__eh_frame" | b".eh_frame" => self.eh_frame.take(),
            b"__eh_frame_hdr" | b".eh_frame_hdr" => self.eh_frame_hdr.take(),
            b"__debug_frame" | b".debug_frame" => self.debug_frame.take(),
            b".pdata" => self.pdata.take(),
            b".rdata" => self.rdata.take(),
            b".xdata" => self.xdata.take(),
            _ => None,
        }
    }
    fn segment_svma_range(&mut self, name: &[u8]) -> Option<Range<u64>> {
        match name {
            b"__TEXT" => self.text_segment_svma.clone(),
            _ => None,
        }
    }
    fn segment_data(&mut self, name: &[u8]) -> Option<D> {
        match name {
            b"__TEXT" => self.text_segment.take(),
            _ => None,
        }
    }
}

impl<D: Deref<Target = [u8]>> Module<D> {
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    pub fn new(
        name: String,
        avma_range: core::ops::Range<u64>,
        base_avma: u64,
        mut section_info: impl ModuleSectionInfo<D>,
    ) -> Self {
        let unwind_data = ModuleUnwindDataInternal::new(&mut section_info);

        Self {
            name,
            avma_range,
            base_avma,
            base_svma: section_info.base_svma(),
            unwind_data: Arc::new(unwind_data),
            cache_key: next_global_module_cache_key(),
        }
    }

    
    pub fn avma_range(&self) -> core::ops::Range<u64> {
        self.avma_range.clone()
    }

    
    
    pub fn base_avma(&self) -> u64 {
        self.base_avma
    }

    
    pub fn name(&self) -> &str {
        &self.name
    }

    
    fn relative_address(&self, address: u64) -> Option<u32> {
        if !self.avma_range.contains(&address) {
            return None;
        }
        
        u32::try_from(address.checked_sub(self.base_avma)?).ok()
    }
}

#[cfg(test)]
mod cache_key_counter_tests {
    use super::*;

    #[test]
    fn cache_keys_do_not_wrap_at_sixteen_bits() {
        let counter = CacheKeyCounter::new(u16::MAX.into());
        assert_eq!(next_module_cache_key(&counter), 65535);
        assert_eq!(next_module_cache_key(&counter), 65536);
    }

    #[cfg(target_has_atomic = "64")]
    #[test]
    fn exhausted_cache_key_is_never_reused() {
        let counter = CacheKeyCounter::new(FIRST_FRAME_KEY_BIT - 1);
        assert_eq!(next_module_cache_key(&counter), FIRST_FRAME_KEY_BIT - 1);
        assert!(std::panic::catch_unwind(|| next_module_cache_key(&counter)).is_err());
        assert_eq!(counter.load(Ordering::Relaxed), FIRST_FRAME_KEY_BIT);
        assert!(std::panic::catch_unwind(|| next_module_cache_key(&counter)).is_err());
    }
}

#[cfg(test)]
mod cache_key_tests {
    use super::*;
    use crate::aarch64::{CacheAarch64, UnwindRegsAarch64, UnwinderAarch64};
    use crate::rule_cache::CacheStats;

    fn module(start: u64) -> Module<Vec<u8>> {
        Module::new(
            "lib".into(),
            start..start + 0x1000,
            start,
            ExplicitModuleSectionInfo::default(),
        )
    }

    fn unwinder(modules: &[&Module<Vec<u8>>]) -> UnwinderAarch64<Vec<u8>> {
        let mut unwinder = UnwinderAarch64::new();
        for module in modules {
            unwinder.add_module((*module).clone());
        }
        unwinder
    }

    
    
    fn unwind(
        unwinder: &UnwinderAarch64<Vec<u8>>,
        cache: &mut CacheAarch64,
        pc: u64,
    ) -> (u64, u64) {
        let before: CacheStats = cache.stats();
        let mut read_stack = |_| Err(());
        let mut regs = UnwindRegsAarch64::new(0x1234, 0x100, 0x200);
        let _ = unwinder.unwind_frame(
            FrameAddress::from_instruction_pointer(pc),
            &mut regs,
            cache,
            &mut read_stack,
        );
        let after = cache.stats();
        (
            after.hit_count - before.hit_count,
            after.miss_wrong_modules_count - before.miss_wrong_modules_count,
        )
    }

    #[test]
    fn caches_with_a_shared_cache_share_cached_rules() {
        use crate::aarch64::SharedCacheAarch64;
        use alloc::sync::Arc;

        let lib = module(0x1000);
        let a = unwinder(&[&lib]);
        let shared = Arc::new(SharedCacheAarch64::new());
        let mut first = CacheAarch64::with_shared(shared.clone());
        let mut second = CacheAarch64::with_shared(shared);
        let mut separate = CacheAarch64::new();

        assert_eq!(unwind(&a, &mut first, 0x1100), (0, 0));
        assert_eq!(unwind(&a, &mut second, 0x1100), (1, 0));
        assert_eq!(unwind(&a, &mut separate, 0x1100), (0, 0));
        
        assert_eq!(first.stats().total(), 1);
        assert_eq!(second.stats().hits(), 1);
    }

    
    #[test]
    fn shared_cache_on_threads() {
        use crate::aarch64::SharedCacheAarch64;
        use alloc::sync::Arc;

        let a = Arc::new(unwinder(&[&module(0x1000)]));
        let shared = Arc::new(SharedCacheAarch64::new());
        let threads: Vec<_> = (0..4)
            .map(|_| {
                let a = a.clone();
                let mut cache = CacheAarch64::with_shared(shared.clone());
                std::thread::spawn(move || {
                    for pc in (0x1000..0x2000).step_by(4) {
                        unwind(&a, &mut cache, pc);
                    }
                    cache.stats()
                })
            })
            .collect();
        let total: u64 = threads.into_iter().map(|t| t.join().unwrap().total()).sum();
        assert_eq!(total, 4 * 0x400);
    }

    #[test]
    fn clones_of_a_module_share_cached_rules() {
        let lib = module(0x1000);
        let a = unwinder(&[&lib]);
        let mut b = unwinder(&[&lib]);
        let c = unwinder(&[&module(0x1000)]);
        let mut cache = CacheAarch64::new();

        assert_eq!(unwind(&a, &mut cache, 0x1100), (0, 0));
        assert_eq!(unwind(&b, &mut cache, 0x1100), (1, 0));
        
        b.add_module(module(0x8000));
        assert_eq!(unwind(&b, &mut cache, 0x1100), (1, 0));
        
        assert_eq!(unwind(&c, &mut cache, 0x1100), (0, 1));
        assert_eq!(unwind(&a, &mut cache, 0x1100), (0, 1));
    }

    #[test]
    fn one_unwinder_works_with_both_allocation_policies() {
        use crate::cache::MustNotAllocateDuringUnwind;
        let a = unwinder(&[&module(0x1000)]);
        let mut cache = CacheAarch64::<MustNotAllocateDuringUnwind>::default();
        let mut read_stack = |_| Err(());
        let mut regs = UnwindRegsAarch64::new(0x1234, 0x100, 0x200);
        let address = FrameAddress::from_instruction_pointer(0x1100);
        let _ = a.unwind_frame(address, &mut regs, &mut cache, &mut read_stack);
        assert_eq!(cache.stats().total(), 1);
        assert_eq!(unwind(&a, &mut CacheAarch64::new(), 0x1100), (0, 0));
    }

    #[test]
    fn addresses_outside_of_modules_do_not_use_the_cache() {
        let mut a = unwinder(&[&module(0x1000)]);
        let mut cache = CacheAarch64::new();

        unwind(&a, &mut cache, 0x5000);
        unwind(&a, &mut cache, 0x5000);
        assert_eq!(cache.stats().total(), 0);
        
        a.add_module(module(0x5000));
        assert_eq!(unwind(&a, &mut cache, 0x5000), (0, 0));
        assert_eq!(unwind(&a, &mut cache, 0x5000), (1, 0));
        assert_eq!(cache.stats().total(), 2);
    }

    #[test]
    fn first_frames_and_return_addresses_do_not_share_rules() {
        let a = unwinder(&[&module(0x1000)]);
        let mut cache = CacheAarch64::new();
        let mut step = |address: FrameAddress| {
            let mut read_stack = |_| Err(());
            let mut regs = UnwindRegsAarch64::new(0x1234, 0x100, 0x200);
            let _ = a.unwind_frame(address, &mut regs, &mut cache, &mut read_stack);
            let stats = cache.stats();
            (stats.hits(), stats.miss_wrong_modules_count)
        };
        
        let pc = FrameAddress::from_instruction_pointer(0x1100);
        let return_address = FrameAddress::from_return_address(0x1101).unwrap();
        assert_eq!(pc.address_for_lookup(), return_address.address_for_lookup());

        assert_eq!(step(pc), (0, 0));
        assert_eq!(step(return_address), (0, 1));
        assert_eq!(step(return_address), (1, 1));
        assert_eq!(step(pc), (1, 2));
        assert_eq!(step(pc), (2, 2));
    }
}

#[cfg(test)]
mod unwind_frame_with_module_tests {
    use super::*;
    use crate::aarch64::{CacheAarch64, UnwindRegsAarch64, UnwinderAarch64};
    use crate::rule_cache::CacheStats;

    type Unw = UnwinderAarch64<Vec<u8>>;

    fn module(start: u64) -> Module<Vec<u8>> {
        Module::new(
            "lib".into(),
            start..start + 0x1000,
            start,
            ExplicitModuleSectionInfo::default(),
        )
    }

    
    type Outcome = (Result<Option<FrameAddress>, Error>, u64, CacheStats);

    fn unwind(
        cache: &mut CacheAarch64,
        f: impl FnOnce(
            FrameAddress,
            &mut UnwindRegsAarch64,
            &mut CacheAarch64,
            &mut dyn FnMut(u64) -> Result<u64, ()>,
        ) -> Result<Option<FrameAddress>, Error>,
        return_address: u64,
    ) -> Outcome {
        
        
        let mut read_stack = |addr| match addr {
            0x1000 => Ok(0x2000),
            0x1008 => Ok(0x5678),
            _ => Err(()),
        };
        let mut regs = UnwindRegsAarch64::new(0x1234, 0x1000, 0x1000);
        let address = FrameAddress::from_return_address(return_address).unwrap();
        let result = f(address, &mut regs, cache, &mut read_stack);
        (result, regs.lr(), cache.stats())
    }

    fn with_unwinder(unw: &Unw, cache: &mut CacheAarch64, return_address: u64) -> Outcome {
        unwind(
            cache,
            |address, regs, cache, read_stack| {
                unw.unwind_frame(address, regs, cache, &mut |a| read_stack(a))
            },
            return_address,
        )
    }

    fn with_module(
        module: Option<&Module<Vec<u8>>>,
        cache: &mut CacheAarch64,
        return_address: u64,
    ) -> Outcome {
        unwind(
            cache,
            |address, regs, cache, read_stack| {
                Unwinder::unwind_frame_with_module(module, address, regs, cache, &mut |a| {
                    read_stack(a)
                })
            },
            return_address,
        )
    }

    #[test]
    fn matches_unwinding_with_an_unwinder() {
        let lib = module(0x8000);
        let mut unw = Unw::new();
        unw.add_module(lib.clone());
        for return_address in [0x8100, 0x3000] {
            let module = Some(&lib).filter(|m| m.avma_range.contains(&(return_address - 1)));
            let expected = with_unwinder(&unw, &mut CacheAarch64::new(), return_address);
            let actual = with_module(module, &mut CacheAarch64::new(), return_address);
            assert_eq!(actual.0, expected.0);
            assert_eq!(actual.1, expected.1);
        }
    }

    #[test]
    fn shares_cached_rules_with_unwinders() {
        let lib = module(0x8000);
        let mut unw = Unw::new();
        unw.add_module(lib.clone());
        let mut cache = CacheAarch64::new();

        let (_, _, stats) = with_module(Some(&lib), &mut cache, 0x8100);
        assert_eq!((stats.hits(), stats.misses()), (0, 1));
        let (_, _, stats) = with_unwinder(&unw, &mut cache, 0x8100);
        assert_eq!((stats.hits(), stats.misses()), (1, 1));
        let (_, _, stats) = with_module(Some(&lib.clone()), &mut cache, 0x8100);
        assert_eq!((stats.hits(), stats.misses()), (2, 1));
        
        let (_, _, stats) = with_module(Some(&module(0x8000)), &mut cache, 0x8100);
        assert_eq!((stats.hits(), stats.misses()), (2, 2));
    }

    #[test]
    fn does_not_cache_the_fallback_rule() {
        let lib = module(0x8000);
        let mut cache = CacheAarch64::new();
        let (result, _, stats) = with_module(None, &mut cache, 0x3000);
        assert_eq!(result, Ok(FrameAddress::from_return_address(0x5678)));
        assert_eq!(stats.total(), 0);
        
        let (result, _, stats) = with_module(Some(&lib), &mut cache, 0x3000);
        assert_eq!(result, Ok(FrameAddress::from_return_address(0x5678)));
        assert_eq!(stats.total(), 0);
        
        let (_, _, stats) = with_module(Some(&lib), &mut cache, 0x8000);
        assert_eq!(stats.total(), 0);
        let (_, _, stats) = with_module(Some(&lib), &mut cache, 0x8001);
        assert_eq!(stats.total(), 1);
    }
}

#[cfg(test)]
mod module_lookup_tests {
    use super::*;
    use crate::x86_64::ArchX86_64;

    type Unw = Unwinder<ArchX86_64, Vec<u8>>;

    #[test]
    fn finds_the_module_that_contains_an_address() {
        let mut unw = Unw::new();
        let mut reference: Vec<u64> = Vec::new();
        let mut x: u64 = 0x9e37_79b9_7f4a_7c15;
        for _ in 0..500 {
            x ^= x << 13;
            x ^= x >> 7;
            x ^= x << 17;
            let start = 0x1000 * (x % 100);
            match reference.binary_search(&start) {
                Ok(i) if x & 1 == 0 => {
                    unw.remove_module(start);
                    reference.remove(i);
                }
                Ok(_) => {}
                Err(i) => {
                    let section_info = ExplicitModuleSectionInfo::<Vec<u8>>::default();
                    unw.add_module(Module::new(
                        String::new(),
                        start..start + 0x100,
                        start,
                        section_info,
                    ));
                    reference.insert(i, start);
                }
            }
            assert_eq!(unw.module_starts, reference);
            for addr in (0..0x1000 * 101).step_by(0x80) {
                let expected = reference
                    .iter()
                    .copied()
                    .find(|&s| s <= addr && addr < s + 0x100);
                let found = unw
                    .find_module_for_address(addr)
                    .map(|(m, _)| m.avma_range.start);
                assert_eq!(found, expected, "lookup of {addr:#x}");
                assert_eq!(unw.is_address_in_module(addr), expected.is_some());
            }
        }
        assert_eq!(
            unw.max_known_code_address(),
            reference.last().unwrap() + 0x100
        );
    }
}

#[cfg(all(test, feature = "pe"))]
mod pe_section_info_tests {
    use super::*;

    #[test]
    fn explicit_pdata_selects_pe_unwind_info_with_rva_ranges() {
        let mut section_info = ExplicitModuleSectionInfo {
            base_svma: 0x1_4000_0000,
            text_svma: Some(0x1_4000_1000..0x1_4000_2000),
            text: Some(vec![0xc3]),
            pdata: Some(vec![]),
            xdata_svma: Some(0x1_4000_3000..0x1_4000_3100),
            xdata: Some(vec![1, 2]),
            eh_frame: Some(vec![]),
            ..Default::default()
        };
        let ModuleUnwindDataInternal::PeUnwindInfo {
            rdata, xdata, text, ..
        } = ModuleUnwindDataInternal::new(&mut section_info)
        else {
            panic!("expected PE unwind info");
        };
        assert!(rdata.is_none());
        let xdata = xdata.unwrap();
        assert_eq!(xdata.rva_range, 0x3000..0x3100);
        assert_eq!(&xdata.data[..], &[1, 2]);
        assert_eq!(text.unwrap().rva_range, 0x1000..0x2000);
    }
}
