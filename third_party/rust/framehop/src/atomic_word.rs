#[cfg(not(target_has_atomic = "64"))]
use core::sync::atomic::AtomicU32;
#[cfg(target_has_atomic = "64")]
use core::sync::atomic::AtomicU64;
use core::sync::atomic::Ordering;









#[derive(Default)]
pub struct AtomicWord {
    #[cfg(target_has_atomic = "64")]
    value: AtomicU64,
    #[cfg(not(target_has_atomic = "64"))]
    halves: [AtomicU32; 2],
}

impl AtomicWord {
    #[inline(always)]
    pub fn load(&self) -> u64 {
        #[cfg(target_has_atomic = "64")]
        {
            self.value.load(Ordering::Relaxed)
        }
        #[cfg(not(target_has_atomic = "64"))]
        {
            let low = self.halves[0].load(Ordering::Relaxed);
            let high = self.halves[1].load(Ordering::Relaxed);
            u64::from(low) | (u64::from(high) << 32)
        }
    }

    #[inline(always)]
    pub fn store(&self, value: u64) {
        #[cfg(target_has_atomic = "64")]
        {
            self.value.store(value, Ordering::Relaxed)
        }
        #[cfg(not(target_has_atomic = "64"))]
        {
            self.halves[0].store(value as u32, Ordering::Relaxed);
            self.halves[1].store((value >> 32) as u32, Ordering::Relaxed);
        }
    }
}
