use core::marker::PhantomData;

use super::arch::Lr64Arch;
use super::unwindregs::UnwindRegsLr64;
use crate::add_signed::checked_add_signed;
use crate::error::Error;
use crate::unwind_rule::{pack_fields, unpack_fields, UnwindRule};










#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum FrameRuleLr64 {
    
    
    
    
    NoOp,
    
    
    NoOpIfFirstFrameOtherwiseChaseFramePointer,
    
    
    OffsetSp { sp_offset_by_16: u16 },
    
    
    
    OffsetSpIfFirstFrameOtherwiseStackEndsHere { sp_offset_by_16: u16 },
    
    
    OffsetSpAndRestoreFp {
        sp_offset_by_16: u16,
        fp_storage_offset_from_sp_by_8: i16,
    },
    
    OffsetSpAndRestoreRa {
        sp_offset_by_16: u16,
        ra_storage_offset_from_sp_by_8: i16,
    },
    
    OffsetSpAndRestoreFpAndRa {
        sp_offset_by_16: u16,
        fp_storage_offset_from_sp_by_8: i16,
        ra_storage_offset_from_sp_by_8: i16,
    },
    
    
    
    UseFramePointer {
        sp_offset_from_fp_by_8: u16,
        fp_storage_offset_from_fp_by_8: i16,
        ra_storage_offset_from_fp_by_8: i16,
    },
    
    
    
    
    ChaseFramePointer,
}

impl FrameRuleLr64 {
    
    
    fn to_word(self) -> u64 {
        let (tag, fields) = match self {
            FrameRuleLr64::NoOp => (0, [0; 3]),
            FrameRuleLr64::NoOpIfFirstFrameOtherwiseChaseFramePointer => (1, [0; 3]),
            FrameRuleLr64::OffsetSp { sp_offset_by_16 } => (2, [sp_offset_by_16, 0, 0]),
            FrameRuleLr64::OffsetSpIfFirstFrameOtherwiseStackEndsHere { sp_offset_by_16 } => {
                (3, [sp_offset_by_16, 0, 0])
            }
            FrameRuleLr64::OffsetSpAndRestoreFp {
                sp_offset_by_16,
                fp_storage_offset_from_sp_by_8,
            } => (
                4,
                [sp_offset_by_16, fp_storage_offset_from_sp_by_8 as u16, 0],
            ),
            FrameRuleLr64::OffsetSpAndRestoreRa {
                sp_offset_by_16,
                ra_storage_offset_from_sp_by_8,
            } => (
                5,
                [sp_offset_by_16, ra_storage_offset_from_sp_by_8 as u16, 0],
            ),
            FrameRuleLr64::OffsetSpAndRestoreFpAndRa {
                sp_offset_by_16,
                fp_storage_offset_from_sp_by_8,
                ra_storage_offset_from_sp_by_8,
            } => (
                6,
                [
                    sp_offset_by_16,
                    fp_storage_offset_from_sp_by_8 as u16,
                    ra_storage_offset_from_sp_by_8 as u16,
                ],
            ),
            FrameRuleLr64::UseFramePointer {
                sp_offset_from_fp_by_8,
                fp_storage_offset_from_fp_by_8,
                ra_storage_offset_from_fp_by_8,
            } => (
                7,
                [
                    sp_offset_from_fp_by_8,
                    fp_storage_offset_from_fp_by_8 as u16,
                    ra_storage_offset_from_fp_by_8 as u16,
                ],
            ),
            FrameRuleLr64::ChaseFramePointer => (8, [0; 3]),
        };
        pack_fields(tag, fields)
    }

    
    #[inline(always)]
    fn from_word(word: u64) -> Option<Self> {
        let (tag, [a, b, c]) = unpack_fields(word);
        Some(match tag {
            0 => FrameRuleLr64::NoOp,
            1 => FrameRuleLr64::NoOpIfFirstFrameOtherwiseChaseFramePointer,
            2 => FrameRuleLr64::OffsetSp { sp_offset_by_16: a },
            3 => FrameRuleLr64::OffsetSpIfFirstFrameOtherwiseStackEndsHere { sp_offset_by_16: a },
            4 => FrameRuleLr64::OffsetSpAndRestoreFp {
                sp_offset_by_16: a,
                fp_storage_offset_from_sp_by_8: b as i16,
            },
            5 => FrameRuleLr64::OffsetSpAndRestoreRa {
                sp_offset_by_16: a,
                ra_storage_offset_from_sp_by_8: b as i16,
            },
            6 => FrameRuleLr64::OffsetSpAndRestoreFpAndRa {
                sp_offset_by_16: a,
                fp_storage_offset_from_sp_by_8: b as i16,
                ra_storage_offset_from_sp_by_8: c as i16,
            },
            7 => FrameRuleLr64::UseFramePointer {
                sp_offset_from_fp_by_8: a,
                fp_storage_offset_from_fp_by_8: b as i16,
                ra_storage_offset_from_fp_by_8: c as i16,
            },
            8 => FrameRuleLr64::ChaseFramePointer,
            _ => return None,
        })
    }

    
    pub fn exec<A, F>(
        self,
        is_first_frame: bool,
        regs: &mut UnwindRegsLr64<A>,
        read_stack: &mut F,
    ) -> Result<Option<u64>, Error>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        let ra = regs.ra();
        let sp = regs.sp();
        let fp = regs.fp();

        let mut read = |addr: u64| read_stack(addr).map_err(|_| Error::CouldNotReadStack(addr));

        let (new_ra, new_sp, new_fp) = match self {
            FrameRuleLr64::NoOp => {
                if !is_first_frame {
                    return Err(Error::DidNotAdvance);
                }
                (ra, sp, fp)
            }
            FrameRuleLr64::NoOpIfFirstFrameOtherwiseChaseFramePointer => {
                if is_first_frame {
                    (ra, sp, fp)
                } else {
                    match chase_frame_pointer(sp, fp, &mut read)? {
                        Some(frame) => frame,
                        None => return Ok(None),
                    }
                }
            }
            FrameRuleLr64::OffsetSp { sp_offset_by_16 } => {
                if !is_first_frame {
                    return Err(Error::DidNotAdvance);
                }
                (ra, offset_sp(sp, sp_offset_by_16)?, fp)
            }
            FrameRuleLr64::OffsetSpIfFirstFrameOtherwiseStackEndsHere { sp_offset_by_16 } => {
                if !is_first_frame {
                    return Ok(None);
                }
                (ra, offset_sp(sp, sp_offset_by_16)?, fp)
            }
            FrameRuleLr64::OffsetSpAndRestoreFp {
                sp_offset_by_16,
                fp_storage_offset_from_sp_by_8,
            } => {
                if !is_first_frame {
                    return Err(Error::DidNotAdvance);
                }
                let new_sp = offset_sp(sp, sp_offset_by_16)?;
                let new_fp = read(slot(sp, fp_storage_offset_from_sp_by_8)?)?;
                (ra, new_sp, new_fp)
            }
            FrameRuleLr64::OffsetSpAndRestoreRa {
                sp_offset_by_16,
                ra_storage_offset_from_sp_by_8,
            } => {
                let new_sp = offset_sp(sp, sp_offset_by_16)?;
                let new_ra = read(slot(sp, ra_storage_offset_from_sp_by_8)?)?;
                (new_ra, new_sp, fp)
            }
            FrameRuleLr64::OffsetSpAndRestoreFpAndRa {
                sp_offset_by_16,
                fp_storage_offset_from_sp_by_8,
                ra_storage_offset_from_sp_by_8,
            } => {
                let new_sp = offset_sp(sp, sp_offset_by_16)?;
                let new_ra = read(slot(sp, ra_storage_offset_from_sp_by_8)?)?;
                let new_fp = read(slot(sp, fp_storage_offset_from_sp_by_8)?)?;
                (new_ra, new_sp, new_fp)
            }
            FrameRuleLr64::UseFramePointer {
                sp_offset_from_fp_by_8,
                fp_storage_offset_from_fp_by_8,
                ra_storage_offset_from_fp_by_8,
            } => {
                let new_sp = fp
                    .checked_add(u64::from(sp_offset_from_fp_by_8) * 8)
                    .ok_or(Error::IntegerOverflow)?;
                if new_sp <= sp {
                    return Err(Error::StackPointerMovedBackwards);
                }
                let new_ra = read(slot(fp, ra_storage_offset_from_fp_by_8)?)?;
                
                
                let new_fp = read(slot(fp, fp_storage_offset_from_fp_by_8)?)?;
                (new_ra, new_sp, new_fp)
            }
            FrameRuleLr64::ChaseFramePointer => match chase_frame_pointer(sp, fp, &mut read)? {
                Some(frame) => frame,
                None => return Ok(None),
            },
        };
        if new_ra == 0 {
            return Ok(None);
        }
        if !is_first_frame && new_sp == sp {
            return Err(Error::DidNotAdvance);
        }
        regs.set_ra(new_ra);
        regs.set_sp(new_sp);
        regs.set_fp(new_fp);

        Ok(Some(new_ra))
    }
}

#[inline]
fn offset_sp(sp: u64, sp_offset_by_16: u16) -> Result<u64, Error> {
    sp.checked_add(u64::from(sp_offset_by_16) * 16)
        .ok_or(Error::IntegerOverflow)
}

#[inline]
fn slot(base: u64, offset_by_8: i16) -> Result<u64, Error> {
    checked_add_signed(base, i64::from(offset_by_8) * 8).ok_or(Error::IntegerOverflow)
}



fn chase_frame_pointer<F>(sp: u64, fp: u64, read: &mut F) -> Result<Option<(u64, u64, u64)>, Error>
where
    F: FnMut(u64) -> Result<u64, Error>,
{
    if fp == 0 {
        return Ok(None);
    }
    if fp < sp {
        return Err(Error::StackPointerMovedBackwards);
    }
    let fp_location = fp.checked_sub(16).ok_or(Error::IntegerOverflow)?;
    let new_fp = read(fp_location)?;
    if new_fp <= fp || !new_fp.is_multiple_of(8) {
        return Err(Error::FramepointerUnwindingMovedBackwards);
    }
    let new_ra = read(fp_location + 8)?;
    Ok(Some((new_ra, fp, new_fp)))
}


#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct UnwindRuleLr64<A> {
    frame: FrameRuleLr64,
    _arch: PhantomData<A>,
}

impl<A> From<FrameRuleLr64> for UnwindRuleLr64<A> {
    fn from(frame: FrameRuleLr64) -> Self {
        Self {
            frame,
            _arch: PhantomData,
        }
    }
}

impl<A: Lr64Arch> UnwindRule for UnwindRuleLr64<A> {
    type UnwindRegs = UnwindRegsLr64<A>;
    type RuleTable = ();
    type Words = [u64; 1];

    fn to_words(self) -> [u64; 1] {
        [self.frame.to_word()]
    }
    #[inline(always)]
    fn from_words([word]: [u64; 1]) -> Option<Self> {
        FrameRuleLr64::from_word(word).map(Self::from)
    }

    fn rule_for_stub_functions() -> Self {
        FrameRuleLr64::NoOp.into()
    }
    fn rule_for_function_start() -> Self {
        FrameRuleLr64::NoOp.into()
    }
    fn fallback_rule() -> Self {
        if A::FRAME_POINTER_AT_CFA {
            FrameRuleLr64::ChaseFramePointer.into()
        } else {
            FrameRuleLr64::NoOp.into()
        }
    }

    #[inline]
    fn exec<F>(
        self,
        _table: &(),
        is_first_frame: bool,
        regs: &mut UnwindRegsLr64<A>,
        read_stack: &mut F,
    ) -> Result<Option<u64>, Error>
    where
        F: FnMut(u64) -> Result<u64, ()>,
    {
        self.frame.exec(is_first_frame, regs, read_stack)
    }
}

#[cfg(test)]
mod test {
    use super::*;
    use crate::riscv64::{ArchRiscv64, UnwindRegsRiscv64};

    type Regs = UnwindRegsRiscv64;

    #[test]
    fn test_words_round_trip() {
        type Rule = UnwindRuleLr64<ArchRiscv64>;
        let rules = [
            FrameRuleLr64::NoOp,
            FrameRuleLr64::NoOpIfFirstFrameOtherwiseChaseFramePointer,
            FrameRuleLr64::OffsetSp {
                sp_offset_by_16: u16::MAX,
            },
            FrameRuleLr64::OffsetSpIfFirstFrameOtherwiseStackEndsHere { sp_offset_by_16: 7 },
            FrameRuleLr64::OffsetSpAndRestoreFp {
                sp_offset_by_16: 1,
                fp_storage_offset_from_sp_by_8: i16::MIN,
            },
            FrameRuleLr64::OffsetSpAndRestoreRa {
                sp_offset_by_16: 2,
                ra_storage_offset_from_sp_by_8: -1,
            },
            FrameRuleLr64::OffsetSpAndRestoreFpAndRa {
                sp_offset_by_16: 0xabcd,
                fp_storage_offset_from_sp_by_8: -2,
                ra_storage_offset_from_sp_by_8: i16::MAX,
            },
            FrameRuleLr64::UseFramePointer {
                sp_offset_from_fp_by_8: 2,
                fp_storage_offset_from_fp_by_8: 0,
                ra_storage_offset_from_fp_by_8: -1,
            },
            FrameRuleLr64::ChaseFramePointer,
        ];
        for frame in rules {
            let rule = Rule::from(frame);
            assert_eq!(Rule::from_words(rule.to_words()), Some(rule));
        }
        assert_eq!(Rule::from_words([9]), None);
    }

    
    fn reader(stack: &[u64]) -> impl FnMut(u64) -> Result<u64, ()> + '_ {
        |addr| stack.get((addr / 8) as usize).copied().ok_or(())
    }

    #[test]
    fn test_rule_size() {
        assert_eq!(core::mem::size_of::<FrameRuleLr64>(), 8);
        assert_eq!(core::mem::size_of::<UnwindRuleLr64<ArchRiscv64>>(), 8);
    }

    #[test]
    fn test_native_frame_pointer() {
        
        let stack = [0, 0, 0x40, 0x100200, 0, 0, 0x80, 0x100100, 0, 0];
        let mut read_stack = reader(&stack);
        let mut regs = Regs::new(0x100300, 0x8, 0x20);
        let rule = FrameRuleLr64::UseFramePointer {
            sp_offset_from_fp_by_8: 0,
            fp_storage_offset_from_fp_by_8: -2,
            ra_storage_offset_from_fp_by_8: -1,
        };
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Ok(Some(0x100200))
        );
        assert_eq!((regs.sp(), regs.fp()), (0x20, 0x40));
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Ok(Some(0x100100))
        );
        assert_eq!((regs.sp(), regs.fp()), (0x40, 0x80));
    }

    #[test]
    fn test_chase_native_frames() {
        
        
        let mut stack = [0u64; 20];
        stack[0x20 / 8] = 0x60;
        stack[0x28 / 8] = 0x100200;
        stack[0x50 / 8] = 0x90;
        stack[0x58 / 8] = 0x100100;
        let mut read_stack = reader(&stack);
        let mut regs = Regs::new(0x100400, 0x8, 0x30);
        let rule = FrameRuleLr64::ChaseFramePointer;
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Ok(Some(0x100200))
        );
        assert_eq!((regs.sp(), regs.fp()), (0x30, 0x60));
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Ok(Some(0x100100))
        );
        assert_eq!((regs.sp(), regs.fp()), (0x60, 0x90));
    }

    #[test]
    fn test_use_frame_pointer_with_frame_records() {
        
        
        let mut stack = [0u64; 20];
        stack[0x10 / 8] = 0x30;
        stack[0x18 / 8] = 0x100300;
        stack[0x30 / 8] = 0x60;
        stack[0x38 / 8] = 0x100200;
        let mut read_stack = reader(&stack);
        let mut regs = Regs::new(0x100400, 0x8, 0x10);
        let rule = FrameRuleLr64::UseFramePointer {
            sp_offset_from_fp_by_8: 2,
            fp_storage_offset_from_fp_by_8: 0,
            ra_storage_offset_from_fp_by_8: 1,
        };
        assert_eq!(
            rule.exec(true, &mut regs, &mut read_stack),
            Ok(Some(0x100300))
        );
        assert_eq!((regs.sp(), regs.fp()), (0x20, 0x30));
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Ok(Some(0x100200))
        );
        assert_eq!((regs.sp(), regs.fp()), (0x40, 0x60));
    }

    #[test]
    fn test_chase_ends_at_zero_fp() {
        let mut regs = Regs::new(0x100300, 0x1000, 0);
        let original_regs = regs;
        let mut read_stack =
            |_| -> Result<u64, ()> { panic!("a zero frame pointer should not read the stack") };
        for rule in [
            FrameRuleLr64::ChaseFramePointer,
            FrameRuleLr64::NoOpIfFirstFrameOtherwiseChaseFramePointer,
        ] {
            assert_eq!(rule.exec(false, &mut regs, &mut read_stack), Ok(None));
            assert_eq!(regs, original_regs);
        }
    }

    #[test]
    fn test_chase_rejects_invalid_caller_fp() {
        
        
        let stack = [0x8, 0x100100, 0x8, 0x100200, 0x30, 0x100300];
        let mut read_stack = reader(&stack);
        let mut regs = Regs::new(0x100400, 0x8, 0x20);
        assert_eq!(
            FrameRuleLr64::ChaseFramePointer.exec(false, &mut regs, &mut read_stack),
            Err(Error::FramepointerUnwindingMovedBackwards)
        );
    }

    #[test]
    fn test_first_frame_rules() {
        let mut read_stack = |_| -> Result<u64, ()> { Err(()) };
        let mut regs = Regs::new(0x100300, 0x10, 0x20);
        let rule = FrameRuleLr64::OffsetSp { sp_offset_by_16: 2 };
        assert_eq!(
            rule.exec(true, &mut regs, &mut read_stack),
            Ok(Some(0x100300))
        );
        assert_eq!(regs.sp(), 0x30);
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Err(Error::DidNotAdvance)
        );
        let rule = FrameRuleLr64::OffsetSpIfFirstFrameOtherwiseStackEndsHere { sp_offset_by_16: 1 };
        assert_eq!(rule.exec(false, &mut regs, &mut read_stack), Ok(None));
        assert_eq!(
            rule.exec(true, &mut regs, &mut read_stack),
            Ok(Some(0x100300))
        );
        assert_eq!(regs.sp(), 0x40);
    }

    #[test]
    fn test_restore_from_sp() {
        
        let stack = [0, 0, 0x99, 0x100200, 0];
        let mut read_stack = reader(&stack);
        let mut regs = Regs::new(0x100300, 0x0, 0x20);
        let rule = FrameRuleLr64::OffsetSpAndRestoreFpAndRa {
            sp_offset_by_16: 2,
            fp_storage_offset_from_sp_by_8: 2,
            ra_storage_offset_from_sp_by_8: 3,
        };
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Ok(Some(0x100200))
        );
        assert_eq!((regs.sp(), regs.fp(), regs.ra()), (0x20, 0x99, 0x100200));

        
        let mut regs = Regs::new(0x100200, 0x0, 0x20);
        let rule = FrameRuleLr64::OffsetSpAndRestoreFp {
            sp_offset_by_16: 2,
            fp_storage_offset_from_sp_by_8: 2,
        };
        assert_eq!(
            rule.exec(false, &mut regs, &mut read_stack),
            Err(Error::DidNotAdvance)
        );
        assert_eq!(
            rule.exec(true, &mut regs, &mut read_stack),
            Ok(Some(0x100200))
        );
        assert_eq!((regs.sp(), regs.fp(), regs.ra()), (0x20, 0x99, 0x100200));
    }
}
