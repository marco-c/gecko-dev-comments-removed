








































use std::ops::Range;
use std::sync::Arc;

use object::LittleEndian;
use object::elf::{PF_W, PF_X, PT_GNU_EH_FRAME, PT_LOAD, ProgramHeader64};

use framehop::{ExplicitModuleSectionInfo, Module};

use super::elf_file::LoadSegment;
use super::module_data::{ModuleDataSlice, RawModuleData};




pub fn get_module_elf(
    base_avma: u64,
    phdrs: &[ProgramHeader64<LittleEndian>],
    module_data: &Arc<RawModuleData>,
    loads: &[LoadSegment],
) -> Result<Module<ModuleDataSlice>, ()> {
    let endian = LittleEndian;

    let mut min_vaddr = u64::MAX;
    let mut max_vaddr = 0u64;
    let mut text_svma: Option<Range<u64>> = None;
    let mut eh_frame_hdr_svma: Option<Range<u64>> = None;

    for phdr in phdrs {
        let p_type = phdr.p_type.get(endian);
        let p_vaddr = phdr.p_vaddr.get(endian);
        let p_memsz = phdr.p_memsz.get(endian);
        let p_flags = phdr.p_flags.get(endian);
        match p_type {
            PT_LOAD => {
                min_vaddr = min_vaddr.min(p_vaddr);
                max_vaddr = max_vaddr.max(p_vaddr + p_memsz);
                if p_flags.0 & PF_X.0 != 0 && p_flags.0 & PF_W.0 == 0 {
                    
                    text_svma.get_or_insert(p_vaddr..p_vaddr + phdr.p_filesz.get(endian));
                }
            }
            PT_GNU_EH_FRAME => {
                eh_frame_hdr_svma = Some(p_vaddr..p_vaddr + p_memsz);
            }
            _ => {}
        }
    }

    if min_vaddr == u64::MAX {
        return Err(()); 
    }
    let text_svma = text_svma.ok_or(())?;

    
    let module_start_avma = base_avma + min_vaddr;
    let module_end_avma = base_avma + max_vaddr;

    
    let containing_load =
        |svma: u64| -> Option<&LoadSegment> { loads.iter().find(|load| load.svma.contains(&svma)) };

    let svma_to_slice = |svma_range: &Range<u64>| -> Option<ModuleDataSlice> {
        let load = containing_load(svma_range.start)?;
        if svma_range.end > load.svma.end {
            return None;
        }
        let start_offset = load.data_offset + (svma_range.start - load.svma.start) as usize;
        let byte_len = svma_range.end.checked_sub(svma_range.start)? as usize;
        module_data.slice(start_offset, byte_len)
    };

    
    
    let (eh_frame_svma, eh_frame_slice, eh_frame_hdr_slice) =
        if let Some(hdr_range) = eh_frame_hdr_svma.as_ref() {
            let hdr_slice = svma_to_slice(hdr_range);
            let (eh_frame_range, eh_frame_bytes) = hdr_slice
                .as_ref()
                .and_then(|hdr| {
                    decode_eh_frame_ptr(hdr, hdr_range.start).and_then(|eh_frame_start_svma| {
                        
                        
                        
                        let load = containing_load(eh_frame_start_svma)?;
                        let range = eh_frame_start_svma..load.svma.end;
                        let slice = svma_to_slice(&range);
                        Some((range, slice))
                    })
                })
                .map_or((None, None), |(range, slice)| (Some(range), slice));
            (eh_frame_range, eh_frame_bytes, hdr_slice)
        } else {
            (None, None, None)
        };

    let section_info = ExplicitModuleSectionInfo {
        base_svma: 0,
        text_svma: Some(text_svma.clone()),
        text: svma_to_slice(&text_svma),
        stubs_svma: None,
        stub_helper_svma: None,
        got_svma: None,
        unwind_info: None,
        eh_frame_svma,
        eh_frame: eh_frame_slice,
        eh_frame_hdr_svma,
        eh_frame_hdr: eh_frame_hdr_slice,
        debug_frame: None,
        text_segment_svma: None,
        text_segment: None,
        pdata: None,
        rdata_svma: None,
        rdata: None,
        xdata_svma: None,
        xdata: None,
    };

    
    
    let module = Module::new(
        String::new(),
        module_start_avma..module_end_avma,
        base_avma,
        section_info,
    );

    Ok(module)
}

















fn decode_eh_frame_ptr(hdr_bytes: &[u8], hdr_svma_start: u64) -> Option<u64> {
    
    const DW_EH_PE_PCREL: u8 = 0x10;
    const DW_EH_PE_SDATA4: u8 = 0x0b;

    if hdr_bytes.len() < 8 {
        return None;
    }
    if hdr_bytes[0] != 1 {
        
        return None;
    }
    let eh_frame_ptr_enc = hdr_bytes[1];
    if eh_frame_ptr_enc != (DW_EH_PE_PCREL | DW_EH_PE_SDATA4) {
        
        
        return None;
    }

    let raw = i32::from_le_bytes(hdr_bytes[4..8].try_into().ok()?);
    
    let field_svma = hdr_svma_start + 4;
    let eh_frame_svma = field_svma.wrapping_add_signed(i64::from(raw));
    Some(eh_frame_svma)
}
