use core::fmt::Debug;
use core::sync::atomic::{AtomicU8, Ordering};

use super::unwindregs::{UnwindRegsAarch64, ValExpressionValue, MAX_VAL_EXPRESSIONS};
use crate::atomic_word::AtomicWord;








#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct ValExpressionRuleAarch64 {
    
    pub register: u16,
    
    pub tag: Option<u32>,
    
    pub source: u16,
    
    pub offset: i64,
}

impl ValExpressionRuleAarch64 {
    
    
    #[inline]
    pub(crate) fn evaluate(&self, regs: &UnwindRegsAarch64) -> Option<ValExpressionValue> {
        let value = regs.get_reg(self.source)?.checked_add_signed(self.offset)?;
        Some(ValExpressionValue {
            register: self.register,
            tag: self.tag,
            value,
        })
    }
}



pub type ValExpressionRulesAarch64 = [Option<ValExpressionRuleAarch64>; MAX_VAL_EXPRESSIONS];





const LIST_CAPACITY: usize = 15;












#[derive(Default)]
pub struct RuleTableAarch64 {
    lists: [[[AtomicWord; RULE_WORDS]; MAX_VAL_EXPRESSIONS]; LIST_CAPACITY],
    states: [AtomicU8; LIST_CAPACITY],
}


const RULE_WORDS: usize = 3;


const EMPTY: u8 = 0;

const WRITING: u8 = 1;

const READY: u8 = 2;



fn rule_to_words(rule: Option<ValExpressionRuleAarch64>) -> [u64; RULE_WORDS] {
    let Some(rule) = rule else {
        return [0; RULE_WORDS];
    };
    let has_tag = rule.tag.is_some();
    [
        1 | (u64::from(has_tag) << 1)
            | (u64::from(rule.register) << 16)
            | (u64::from(rule.source) << 32),
        u64::from(rule.tag.unwrap_or(0)),
        rule.offset as u64,
    ]
}


fn rule_from_words(words: [u64; RULE_WORDS]) -> Option<ValExpressionRuleAarch64> {
    let [flags, tag, offset] = words;
    if flags & 1 == 0 {
        return None;
    }
    Some(ValExpressionRuleAarch64 {
        register: (flags >> 16) as u16,
        tag: (flags & 2 != 0).then_some(tag as u32),
        source: (flags >> 32) as u16,
        offset: offset as i64,
    })
}

impl RuleTableAarch64 {
    
    
    pub(crate) fn intern(&self, list: &ValExpressionRulesAarch64) -> Option<u8> {
        if list.iter().all(Option::is_none) {
            return Some(0);
        }
        for i in 0..LIST_CAPACITY {
            let mut state = self.states[i].load(Ordering::Acquire);
            if state == EMPTY {
                match self.states[i].compare_exchange(
                    EMPTY,
                    WRITING,
                    Ordering::Relaxed,
                    Ordering::Acquire,
                ) {
                    Ok(_) => {
                        self.store_list(i, list);
                        
                        
                        self.states[i].store(READY, Ordering::Release);
                        return Some(i as u8 + 1);
                    }
                    Err(current) => state = current,
                }
            }
            if state == READY && self.load_list(i) == *list {
                return Some(i as u8 + 1);
            }
            
            
        }
        None
    }

    
    #[inline]
    pub(crate) fn get(&self, index: u8) -> ValExpressionRulesAarch64 {
        let i = usize::from(index) - 1;
        
        
        
        if self.states[i].load(Ordering::Acquire) != READY {
            debug_assert!(false, "rule table entry {index} is not ready");
            return [None; MAX_VAL_EXPRESSIONS];
        }
        self.load_list(i)
    }

    fn store_list(&self, i: usize, list: &ValExpressionRulesAarch64) {
        for (rule, atomics) in list.iter().zip(&self.lists[i]) {
            for (word, atomic) in rule_to_words(*rule).into_iter().zip(atomics) {
                atomic.store(word);
            }
        }
    }

    
    fn load_list(&self, i: usize) -> ValExpressionRulesAarch64 {
        self.lists[i].each_ref().map(|atomics| {
            let words = atomics.each_ref().map(AtomicWord::load);
            rule_from_words(words)
        })
    }

    
    #[cfg(test)]
    fn len(&self) -> usize {
        self.states
            .iter()
            .filter(|s| s.load(Ordering::Acquire) == READY)
            .count()
    }
}

impl Debug for RuleTableAarch64 {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        let mut list = f.debug_list();
        for i in 0..LIST_CAPACITY {
            if self.states[i].load(Ordering::Acquire) == READY {
                list.entry(&self.load_list(i));
            }
        }
        list.finish()
    }
}

#[cfg(test)]
mod test {
    use super::*;

    fn list(source: u16) -> ValExpressionRulesAarch64 {
        [
            Some(ValExpressionRuleAarch64 {
                register: 0,
                tag: Some(0x31584544),
                source,
                offset: 0,
            }),
            None,
        ]
    }

    #[test]
    fn test_rule_words_round_trip() {
        let rules = [
            None,
            Some(ValExpressionRuleAarch64 {
                register: u16::MAX,
                tag: Some(u32::MAX),
                source: u16::MAX,
                offset: i64::MIN,
            }),
            Some(ValExpressionRuleAarch64 {
                register: 0,
                tag: None,
                source: 0,
                offset: 0,
            }),
            Some(ValExpressionRuleAarch64 {
                register: 18,
                tag: Some(0),
                source: 31,
                offset: -8,
            }),
        ];
        for rule in rules {
            assert_eq!(rule_from_words(rule_to_words(rule)), rule);
        }
    }

    #[test]
    fn test_intern() {
        let table = RuleTableAarch64::default();
        assert_eq!(table.intern(&[None; MAX_VAL_EXPRESSIONS]), Some(0));
        assert_eq!(table.len(), 0);
        assert_eq!(table.intern(&list(22)), Some(1));
        assert_eq!(table.intern(&list(19)), Some(2));
        assert_eq!(table.intern(&list(22)), Some(1));
        assert_eq!(table.get(2), list(19));
        assert_eq!(table.len(), 2);
        for source in 0..13 {
            assert_eq!(table.intern(&list(100 + source)), Some(3 + source as u8));
        }
        assert_eq!(table.intern(&list(200)), None);
        
        assert_eq!(table.intern(&list(19)), Some(2));
        assert_eq!(table.len(), LIST_CAPACITY);
    }
}
