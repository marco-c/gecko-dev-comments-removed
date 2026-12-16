







use futures::{future::poll_fn, task::AtomicWaker};
use std::{sync::Mutex, task::Poll};

use super::interface::InterfaceError;



#[derive(Clone, Copy)]
pub enum Phase {
    WaitingForRequests,
    ClosingStores,
    Done,
}

impl Phase {
    pub fn as_str(self) -> &'static str {
        match self {
            Self::WaitingForRequests => "waiting for requests",
            Self::ClosingStores => "closing stores",
            Self::Done => "done",
        }
    }
}

struct State {
    pending: usize,
    closing: bool,
    phase: Phase,
}

static STATE: Mutex<State> = Mutex::new(State {
    pending: 0,
    closing: false,
    phase: Phase::WaitingForRequests,
});
static CHANGED: AtomicWaker = AtomicWaker::new();


#[must_use]
pub struct Guard;



pub fn begin() -> Guard {
    STATE.lock().unwrap().pending += 1;
    Guard
}



pub fn begin_request() -> Result<Guard, InterfaceError> {
    let mut state = STATE.lock().unwrap();
    if state.closing {
        return Err(InterfaceError::Nsresult(nserror::NS_ERROR_ABORT));
    }
    state.pending += 1;
    Ok(Guard)
}



pub fn stop_accepting() -> bool {
    let mut state = STATE.lock().unwrap();
    !std::mem::replace(&mut state.closing, true)
}


pub fn pending() -> usize {
    STATE.lock().unwrap().pending
}

pub fn phase() -> Phase {
    STATE.lock().unwrap().phase
}

pub fn set_phase(phase: Phase) {
    STATE.lock().unwrap().phase = phase;
}

impl Drop for Guard {
    fn drop(&mut self) {
        STATE.lock().unwrap().pending -= 1;
        CHANGED.wake();
    }
}

struct Registration;

impl Drop for Registration {
    fn drop(&mut self) {
        
        drop(CHANGED.take());
    }
}


pub async fn wait_for_idle() {
    let _registration = Registration;
    poll_fn(|cx| {
        CHANGED.register(cx.waker());
        if pending() == 0 {
            Poll::Ready(())
        } else {
            Poll::Pending
        }
    })
    .await;
}
