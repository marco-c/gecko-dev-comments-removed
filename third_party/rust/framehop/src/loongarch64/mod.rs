use gimli::{LoongArch, Register};

use crate::arch::Arch;
use crate::lr64::{Lr64Arch, UnwindRegsLr64};
use crate::{Cache, MayAllocateDuringUnwind, SharedCache, Unwinder};


#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct ArchLoongArch64;

impl Lr64Arch for ArchLoongArch64 {
    const RA: Register = LoongArch::RA;
    const SP: Register = LoongArch::SP;
    const FP: Register = LoongArch::FP;
    const UNWIND_REGS_NAME: &'static str = "UnwindRegsLoongArch64";
    const FRAME_POINTER_AT_CFA: bool = true;
}

impl Arch for ArchLoongArch64 {}



pub type UnwindRegsLoongArch64 = UnwindRegsLr64<ArchLoongArch64>;






pub type UnwinderLoongArch64<D> = Unwinder<ArchLoongArch64, D>;






pub type CacheLoongArch64<P = MayAllocateDuringUnwind> = Cache<ArchLoongArch64, P>;



pub type SharedCacheLoongArch64 = SharedCache<ArchLoongArch64>;
