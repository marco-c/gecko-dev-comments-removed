mod arch;
mod dwarf;
mod instruction_analysis;
#[cfg(feature = "macho")]
mod macho;
#[cfg(feature = "pe")]
mod pe;
mod register_ordering;
pub(crate) mod unwind_rule;
mod unwindregs;

pub use arch::*;
pub use unwindregs::*;

use crate::{Cache, MayAllocateDuringUnwind, SharedCache, Unwinder};






pub type UnwinderX86_64<D> = Unwinder<ArchX86_64, D>;






pub type CacheX86_64<P = MayAllocateDuringUnwind> = Cache<ArchX86_64, P>;



pub type SharedCacheX86_64 = SharedCache<ArchX86_64>;
