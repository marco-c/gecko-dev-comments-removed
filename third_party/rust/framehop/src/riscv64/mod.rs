use gimli::{Register, RiscV};

use crate::arch::Arch;
use crate::lr64::{Lr64Arch, UnwindRegsLr64};
use crate::{Cache, MayAllocateDuringUnwind, SharedCache, Unwinder};


#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct ArchRiscv64;

impl Lr64Arch for ArchRiscv64 {
    const RA: Register = RiscV::RA;
    const SP: Register = RiscV::SP;
    const FP: Register = RiscV::S0;
    const UNWIND_REGS_NAME: &'static str = "UnwindRegsRiscv64";
    const FRAME_POINTER_AT_CFA: bool = true;
}

impl Arch for ArchRiscv64 {}


pub type UnwindRegsRiscv64 = UnwindRegsLr64<ArchRiscv64>;






pub type UnwinderRiscv64<D> = Unwinder<ArchRiscv64, D>;






pub type CacheRiscv64<P = MayAllocateDuringUnwind> = Cache<ArchRiscv64, P>;



pub type SharedCacheRiscv64 = SharedCache<ArchRiscv64>;
