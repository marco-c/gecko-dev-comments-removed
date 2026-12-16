use alloc::boxed::Box;
use alloc::vec::Vec;
use core::sync::atomic::{fence, AtomicUsize, Ordering};

use crate::atomic_word::AtomicWord;
use crate::unwind_rule::UnwindRule;

const CACHE_ENTRY_COUNT: usize = 16381;



pub trait RuleWords: Copy + Default + core::fmt::Debug + AsRef<[u64]> + AsMut<[u64]> {
    
    type Atomic: Default + Send + Sync + AsRef<[AtomicWord]>;
    
    type SlotAlign: Default + Send + Sync;
}


#[derive(Default)]
#[repr(align(32))]
pub struct Align32;

impl RuleWords for [u64; 1] {
    type Atomic = [AtomicWord; 1];
    
    
    type SlotAlign = [Align32; 0];
}

impl RuleWords for [u64; 2] {
    type Atomic = [AtomicWord; 2];
    
    
    type SlotAlign = [u64; 0];
}

















pub struct RuleCache<R: UnwindRule> {
    slots: Box<[Slot<R::Words>]>,
}

#[derive(Default)]
#[repr(C)]
struct Slot<W: RuleWords> {
    
    
    version: AtomicUsize,
    address: AtomicWord,
    key: AtomicWord,
    rule: W::Atomic,
    _align: W::SlotAlign,
}

impl<R: UnwindRule> RuleCache<R> {
    pub fn new() -> Self {
        
        
        let slots: Vec<Slot<R::Words>> = (0..CACHE_ENTRY_COUNT).map(|_| Slot::default()).collect();
        Self {
            slots: slots.into_boxed_slice(),
        }
    }

    
    
    #[inline]
    pub fn lookup(&self, address: u64, key: u64, stats: &mut CacheStats) -> CacheResult<R> {
        let slot_index = (address % (CACHE_ENTRY_COUNT as u64)) as u16;
        let miss = CacheResult::Miss(CacheHandle {
            slot: slot_index,
            address,
            key,
        });
        let slot = &self.slots[slot_index as usize];

        let v1 = slot.version.load(Ordering::Acquire);
        if v1 == 0 {
            stats.miss_empty_slot_count += 1;
            return miss;
        }
        if v1 & 1 != 0 {
            stats.miss_empty_slot_count += 1;
            return miss;
        }
        let entry_address = slot.address.load();
        let entry_key = slot.key.load();
        let mut words = R::Words::default();
        for (word, atomic) in words.as_mut().iter_mut().zip(slot.rule.as_ref()) {
            *word = atomic.load();
        }
        
        
        fence(Ordering::Acquire);
        if slot.version.load(Ordering::Relaxed) != v1 {
            stats.miss_empty_slot_count += 1;
            return miss;
        }

        if entry_key != key {
            stats.miss_wrong_modules_count += 1;
            return miss;
        }
        if entry_address != address {
            stats.miss_wrong_address_count += 1;
            return miss;
        }
        match R::from_words(words) {
            Some(rule) => {
                stats.hit_count += 1;
                CacheResult::Hit(rule)
            }
            None => {
                
                debug_assert!(false, "a cached rule did not decode: {words:?}");
                stats.miss_empty_slot_count += 1;
                miss
            }
        }
    }

    
    
    pub fn insert(&self, handle: CacheHandle, unwind_rule: R) {
        let CacheHandle { slot, address, key } = handle;
        let slot = &self.slots[slot as usize];
        let v = slot.version.load(Ordering::Relaxed);
        if v & 1 != 0 {
            return;
        }
        if slot
            .version
            .compare_exchange(v, v.wrapping_add(1), Ordering::Relaxed, Ordering::Relaxed)
            .is_err()
        {
            return;
        }
        
        
        fence(Ordering::Release);
        slot.address.store(address);
        slot.key.store(key);
        let words = unwind_rule.to_words();
        for (word, atomic) in words.as_ref().iter().zip(slot.rule.as_ref()) {
            atomic.store(*word);
        }
        
        let new_version = match v.wrapping_add(2) {
            0 => 2,
            v => v,
        };
        slot.version.store(new_version, Ordering::Release);
    }
}

pub enum CacheResult<R: UnwindRule> {
    Miss(CacheHandle),
    Hit(R),
}

pub struct CacheHandle {
    slot: u16,
    address: u64,
    key: u64,
}

const _: () = assert!(
    CACHE_ENTRY_COUNT as u64 <= u16::MAX as u64,
    "u16 should be sufficient to store the cache slot index"
);




#[derive(Default, Debug, Clone, Copy)]
pub struct CacheStats {
    
    pub hit_count: u64,
    
    
    
    pub miss_empty_slot_count: u64,
    
    
    
    
    
    pub miss_wrong_modules_count: u64,
    
    
    pub miss_wrong_address_count: u64,
}

impl CacheStats {
    
    pub fn new() -> Self {
        Default::default()
    }

    
    pub fn total(&self) -> u64 {
        self.hits() + self.misses()
    }

    
    pub fn hits(&self) -> u64 {
        self.hit_count
    }

    
    pub fn misses(&self) -> u64 {
        self.miss_empty_slot_count + self.miss_wrong_modules_count + self.miss_wrong_address_count
    }
}

#[cfg(test)]
mod tests {
    use crate::aarch64::unwind_rule::{
        CalleeSavedRulesAarch64, FrameRuleAarch64, UnwindRuleAarch64,
    };
    use crate::arch::ArchRules;
    use crate::riscv64::ArchRiscv64;
    use crate::x86_64::unwind_rule::UnwindRuleX86_64;

    use super::*;

    
    #[cfg(target_pointer_width = "64")]
    #[test]
    fn test_slot_size() {
        use core::mem::{align_of, size_of};
        type SlotOf<R> = Slot<<R as UnwindRule>::Words>;
        assert_eq!(size_of::<SlotOf<UnwindRuleX86_64>>(), 32);
        assert_eq!(align_of::<SlotOf<UnwindRuleX86_64>>(), 32);
        assert_eq!(
            size_of::<SlotOf<<ArchRiscv64 as ArchRules>::UnwindRule>>(),
            32
        );
        assert_eq!(
            align_of::<SlotOf<<ArchRiscv64 as ArchRules>::UnwindRule>>(),
            32
        );
        assert_eq!(size_of::<SlotOf<UnwindRuleAarch64>>(), 40);
    }

    #[test]
    fn test_lookup_insert() {
        let cache = RuleCache::<UnwindRuleX86_64>::new();
        let mut stats = CacheStats::new();
        let CacheResult::Miss(handle) = cache.lookup(0x1234, 7, &mut stats) else {
            panic!("hit in an empty cache");
        };
        assert_eq!(stats.miss_empty_slot_count, 1);
        cache.insert(handle, UnwindRuleX86_64::UseFramePointer);
        assert!(matches!(
            cache.lookup(0x1234, 7, &mut stats),
            CacheResult::Hit(UnwindRuleX86_64::UseFramePointer)
        ));
        assert!(matches!(
            cache.lookup(0x1234, 8, &mut stats),
            CacheResult::Miss(_)
        ));
        assert_eq!(stats.miss_wrong_modules_count, 1);
        let colliding = 0x1234 + CACHE_ENTRY_COUNT as u64;
        assert!(matches!(
            cache.lookup(colliding, 7, &mut stats),
            CacheResult::Miss(_)
        ));
        assert_eq!(stats.miss_wrong_address_count, 1);
        assert_eq!(stats.hits(), 1);
        assert_eq!(stats.total(), 4);
    }

    
    
    #[test]
    fn test_slot_being_written() {
        let cache = RuleCache::<UnwindRuleX86_64>::new();
        let mut stats = CacheStats::new();
        let CacheResult::Miss(handle) = cache.lookup(0x10, 1, &mut stats) else {
            unreachable!()
        };
        cache.insert(handle, UnwindRuleX86_64::JustReturn);
        let slot = &cache.slots[0x10];
        let v = slot.version.load(Ordering::Relaxed);
        slot.version.store(v + 1, Ordering::Relaxed);
        assert!(matches!(
            cache.lookup(0x10, 1, &mut stats),
            CacheResult::Miss(_)
        ));
        
        assert_eq!(stats.miss_empty_slot_count, 2);
        let CacheResult::Miss(handle) = cache.lookup(0x10, 1, &mut stats) else {
            unreachable!()
        };
        cache.insert(handle, UnwindRuleX86_64::UseFramePointer);
        assert_eq!(slot.version.load(Ordering::Relaxed), v + 1);
        slot.version.store(v, Ordering::Relaxed);
        assert!(matches!(
            cache.lookup(0x10, 1, &mut stats),
            CacheResult::Hit(UnwindRuleX86_64::JustReturn)
        ));
    }

    
    #[test]
    fn test_version_skips_zero() {
        let cache = RuleCache::<UnwindRuleX86_64>::new();
        let mut stats = CacheStats::new();
        cache.slots[5]
            .version
            .store(usize::MAX - 1, Ordering::Relaxed);
        let CacheResult::Miss(handle) = cache.lookup(5, 1, &mut stats) else {
            unreachable!()
        };
        cache.insert(handle, UnwindRuleX86_64::JustReturn);
        assert_eq!(cache.slots[5].version.load(Ordering::Relaxed), 2);
        assert!(matches!(
            cache.lookup(5, 1, &mut stats),
            CacheResult::Hit(UnwindRuleX86_64::JustReturn)
        ));
    }

    
    
    #[cfg(feature = "std")]
    #[test]
    fn test_concurrent_no_torn_reads() {
        extern crate std;
        use std::sync::Arc;
        use std::thread;

        
        
        fn rule_for(address: u64, key: u64) -> UnwindRuleAarch64 {
            let frame = FrameRuleAarch64::OffsetSpAndRestoreFpAndLr {
                sp_offset_by_16: (address ^ key) as u16,
                fp_storage_offset_from_sp_by_8: (key as i16).wrapping_mul(3),
                lr_storage_offset_from_sp_by_8: address as i16,
            };
            let callee_saved = if key & 1 == 0 {
                CalleeSavedRulesAarch64::ALL_UNKNOWN
            } else {
                CalleeSavedRulesAarch64::ALL_UNCHANGED
            };
            UnwindRuleAarch64::new(frame, callee_saved, (key % 16) as u8)
        }

        let cache = Arc::new(RuleCache::<UnwindRuleAarch64>::new());
        let threads: Vec<_> = (0..8u64)
            .map(|t| {
                let cache = cache.clone();
                thread::spawn(move || {
                    let mut stats = CacheStats::new();
                    
                    for i in 0..200_000u64 {
                        let address = (i % 4) * CACHE_ENTRY_COUNT as u64 + (i % 3);
                        let key = (t + i) % 5 + 1;
                        match cache.lookup(address, key, &mut stats) {
                            CacheResult::Hit(rule) => assert_eq!(rule, rule_for(address, key)),
                            CacheResult::Miss(h) => cache.insert(h, rule_for(address, key)),
                        }
                    }
                    stats
                })
            })
            .collect();
        let mut hits = 0;
        for t in threads {
            hits += t.join().unwrap().hit_count;
        }
        assert!(hits > 0);
    }
}
