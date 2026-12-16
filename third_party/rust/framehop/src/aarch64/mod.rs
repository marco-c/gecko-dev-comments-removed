mod arch;
mod dwarf;
mod instruction_analysis;
#[cfg(feature = "macho")]
mod macho;
#[cfg(feature = "pe")]
mod pe;
mod rule_table;
pub(crate) mod unwind_rule;
mod unwindregs;

pub use arch::*;
pub use unwindregs::*;

use crate::{Cache, MayAllocateDuringUnwind, SharedCache, Unwinder};






pub type UnwinderAarch64<D> = Unwinder<ArchAarch64, D>;






pub type CacheAarch64<P = MayAllocateDuringUnwind> = Cache<ArchAarch64, P>;



pub type SharedCacheAarch64 = SharedCache<ArchAarch64>;
