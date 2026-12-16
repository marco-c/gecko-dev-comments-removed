use crate::error::Error;
use crate::rule_cache::RuleWords;

pub trait UnwindRule: Copy + core::fmt::Debug {
    type UnwindRegs;

    
    
    
    
    type RuleTable: Default + Send + Sync;

    
    type Words: RuleWords;

    
    
    fn to_words(self) -> Self::Words;

    
    
    fn from_words(words: Self::Words) -> Option<Self>;

    fn exec<F>(
        self,
        table: &Self::RuleTable,
        is_first_frame: bool,
        regs: &mut Self::UnwindRegs,
        read_stack: &mut F,
    ) -> Result<Option<u64>, Error>
    where
        F: FnMut(u64) -> Result<u64, ()>;

    fn rule_for_stub_functions() -> Self;
    fn rule_for_function_start() -> Self;
    fn fallback_rule() -> Self;
}



#[inline(always)]
pub(crate) fn pack_fields(tag: u16, fields: [u16; 3]) -> u64 {
    u64::from(tag)
        | (u64::from(fields[0]) << 16)
        | (u64::from(fields[1]) << 32)
        | (u64::from(fields[2]) << 48)
}


#[inline(always)]
pub(crate) fn unpack_fields(word: u64) -> (u16, [u16; 3]) {
    (
        word as u16,
        [
            (word >> 16) as u16,
            (word >> 32) as u16,
            (word >> 48) as u16,
        ],
    )
}


#[inline(always)]
pub(crate) fn pack_bytes(low: u8, high: u8) -> u16 {
    u16::from(low) | (u16::from(high) << 8)
}


#[inline(always)]
pub(crate) fn unpack_bytes(field: u16) -> (u8, u8) {
    (field as u8, (field >> 8) as u8)
}
