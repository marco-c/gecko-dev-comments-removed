use alloc::boxed::Box;
use alloc::sync::Arc;

use crate::arch::Arch;
use crate::dwarf::RuleTable;
use crate::rule_cache::RuleCache;

pub use crate::rule_cache::CacheStats;





pub trait AllocationPolicy: sealed::AllocationPolicySealed {}

pub(crate) mod sealed {
    
    
    pub trait AllocationPolicySealed {
        type GimliUnwindContextStorage<R: gimli::ReaderOffset>: gimli::UnwindContextStorage<R>;
        type GimliEvaluationStorage<R: gimli::Reader>: gimli::EvaluationStorage<R>;
    }
}








pub struct MustNotAllocateDuringUnwind;


pub struct StoreOnStack;

impl<RO: gimli::ReaderOffset> gimli::UnwindContextStorage<RO> for StoreOnStack {
    type Rules = [(gimli::Register, gimli::RegisterRule<RO>); 192];
    type Stack = [gimli::UnwindTableRow<RO, Self>; 4];
}

impl<R: gimli::Reader> gimli::EvaluationStorage<R> for StoreOnStack {
    type Stack = [gimli::Value; 64];
    type ExpressionStack = [(R, R); 4];
    type Result = [gimli::Piece<R>; 1];
}

impl AllocationPolicy for MustNotAllocateDuringUnwind {}
impl sealed::AllocationPolicySealed for MustNotAllocateDuringUnwind {
    type GimliUnwindContextStorage<R: gimli::ReaderOffset> = StoreOnStack;
    type GimliEvaluationStorage<R: gimli::Reader> = StoreOnStack;
}






pub struct MayAllocateDuringUnwind;
impl AllocationPolicy for MayAllocateDuringUnwind {}
impl sealed::AllocationPolicySealed for MayAllocateDuringUnwind {
    type GimliUnwindContextStorage<R: gimli::ReaderOffset> = gimli::StoreOnHeap;
    type GimliEvaluationStorage<R: gimli::Reader> = gimli::StoreOnHeap;
}












pub struct SharedCache<A: Arch> {
    pub(crate) rule_cache: RuleCache<A::UnwindRule>,
    pub(crate) rule_table: RuleTable<A>,
}

impl<A: Arch> SharedCache<A> {
    
    pub fn new() -> Self {
        Self {
            rule_cache: RuleCache::new(),
            rule_table: Default::default(),
        }
    }
}

impl<A: Arch> Default for SharedCache<A> {
    fn default() -> Self {
        Self::new()
    }
}






#[repr(align(128))]
pub(crate) struct LocalCache<P: AllocationPolicy> {
    pub(crate) stats: CacheStats,
    pub(crate) gimli_unwind_context:
        gimli::UnwindContext<usize, P::GimliUnwindContextStorage<usize>>,
}

















pub struct Cache<A: Arch, P: AllocationPolicy = MayAllocateDuringUnwind> {
    pub(crate) local: Box<LocalCache<P>>,
    pub(crate) shared: Arc<SharedCache<A>>,
}

impl<A: Arch> Cache<A, MayAllocateDuringUnwind> {
    
    
    pub fn new() -> Self {
        Self::default()
    }
}

impl<A: Arch, P: AllocationPolicy> Default for Cache<A, P> {
    
    fn default() -> Self {
        Self::with_shared(Arc::new(SharedCache::new()))
    }
}

impl<A: Arch, P: AllocationPolicy> Cache<A, P> {
    
    pub fn with_shared(shared: Arc<SharedCache<A>>) -> Self {
        Self {
            local: Box::new(LocalCache {
                stats: CacheStats::new(),
                gimli_unwind_context: gimli::UnwindContext::new_in(),
            }),
            shared,
        }
    }

    
    pub fn shared(&self) -> &Arc<SharedCache<A>> {
        &self.shared
    }

    
    pub fn stats(&self) -> CacheStats {
        self.local.stats
    }
}
