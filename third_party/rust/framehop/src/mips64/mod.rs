use gimli::{Register, MIPS};

use crate::arch::Arch;
use crate::lr64::{Lr64Arch, UnwindRegsLr64};
use crate::{Cache, MayAllocateDuringUnwind, SharedCache, Unwinder};




#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct ArchMips64;

impl Lr64Arch for ArchMips64 {
    const RA: Register = MIPS::RA;
    const SP: Register = MIPS::SP;
    const FP: Register = MIPS::FP;
    const UNWIND_REGS_NAME: &'static str = "UnwindRegsMips64";
    const FRAME_POINTER_AT_CFA: bool = false;
}

impl Arch for ArchMips64 {}



pub type UnwindRegsMips64 = UnwindRegsLr64<ArchMips64>;






pub type UnwinderMips64<D> = Unwinder<ArchMips64, D>;






pub type CacheMips64<P = MayAllocateDuringUnwind> = Cache<ArchMips64, P>;



pub type SharedCacheMips64 = SharedCache<ArchMips64>;
