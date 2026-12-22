



mod error;

pub use error::{ApiError, ApiResult, Error, Result};

use chrono::{DateTime, Duration, Utc};
use error_support::handle_error;
use parking_lot::{Mutex, RwLock};
use uuid::Uuid;

uniffi::setup_scaffolding!("context_id");

mod callback;
pub use callback::{ContextIdCallback, DefaultContextIdCallback};


#[derive(uniffi::Object)]
pub struct ContextIDComponent {
    inner: Mutex<ContextIDComponentInner>,
}

#[uniffi::export]
impl ContextIDComponent {
    
    
    
    #[uniffi::constructor]
    pub fn new(
        init_context_id: &str,
        creation_timestamp_s: i64,
        callback: Box<dyn ContextIdCallback>,
    ) -> Self {
        Self {
            inner: Mutex::new(ContextIDComponentInner::new(
                init_context_id,
                creation_timestamp_s,
                callback,
                Utc::now(),
            )),
        }
    }

    
    #[handle_error(Error)]
    pub fn request(&self, rotation_days_in_s: u8) -> ApiResult<String> {
        let mut inner = self.inner.lock();
        inner.request(rotation_days_in_s, Utc::now())
    }

    
    #[handle_error(Error)]
    pub fn force_rotation(&self) -> ApiResult<()> {
        let mut inner = self.inner.lock();
        inner.force_rotation(Utc::now());
        Ok(())
    }

    
    
    #[handle_error(Error)]
    pub fn unset_callback(&self) -> ApiResult<()> {
        let mut inner = self.inner.lock();
        inner.unset_callback();
        Ok(())
    }
}

struct ContextIDComponentInner {
    context_id: String,
    creation_timestamp: DateTime<Utc>,
    callback_handle: RwLock<Box<dyn ContextIdCallback>>,
}

impl ContextIDComponentInner {
    pub fn new(
        init_context_id: &str,
        creation_timestamp_s: i64,
        callback: Box<dyn ContextIdCallback>,
        now: DateTime<Utc>,
    ) -> Self {
        
        
        
        let (context_id, generated_context_id) = match init_context_id
            .trim()
            .trim_start_matches('{')
            .trim_end_matches('}')
        {
            "" => (Uuid::new_v4().to_string(), true),
            
            
            s => match Uuid::parse_str(s) {
                Ok(_) => (s.to_string(), false),
                Err(_) => (Uuid::new_v4().to_string(), true),
            },
        };

        let (creation_timestamp, generated_creation_timestamp, force_rotation) =
            match (generated_context_id, creation_timestamp_s) {
                
                (true, _) => (now, true, false),
                
                
                
                
                (false, secs) if secs > 0 => DateTime::<Utc>::from_timestamp(secs, 0)
                    .map(|ts| (ts, false, false))
                    .unwrap_or((now, true, true)),
                
                (false, 0) => (now, true, false),
                
                (false, _) => (now, true, true),
            };

        let mut instance = Self {
            context_id,
            creation_timestamp,
            callback_handle: RwLock::new(callback),
        };

        if force_rotation {
            
            instance.force_rotation(creation_timestamp)
        } else if generated_context_id || generated_creation_timestamp {
            
            instance.persist();
        }

        instance
    }

    pub fn request(&mut self, rotation_days: u8, now: DateTime<Utc>) -> Result<String> {
        if rotation_days == 0 {
            return Ok(self.context_id.clone());
        }

        let age = now - self.creation_timestamp;
        if age >= Duration::days(rotation_days.into()) {
            self.rotate_context_id(now);
        }

        Ok(self.context_id.clone())
    }

    fn rotate_context_id(&mut self, now: DateTime<Utc>) {
        let original_context_id = self.context_id.clone();

        self.context_id = Uuid::new_v4().to_string();
        self.creation_timestamp = now;
        self.persist();

        
        
        
        
        self.callback_handle
            .read()
            .rotated(original_context_id.clone());
    }

    pub fn force_rotation(&mut self, now: DateTime<Utc>) {
        self.rotate_context_id(now);
    }

    pub fn persist(&self) {
        self.callback_handle
            .read()
            .persist(self.context_id.clone(), self.creation_timestamp.timestamp());
    }

    pub fn unset_callback(&mut self) {
        self.callback_handle = RwLock::new(Box::new(DefaultContextIdCallback));
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::callback::utils::SpyCallback;
    use chrono::Utc;
    use lazy_static::lazy_static;

    
    const FAKE_NOW_TS: i64 = 1745859061;
    const TEST_CONTEXT_ID: &str = "decafbad-0cd1-0cd2-0cd3-decafbad1000";
    
    const FAKE_LONG_AGO_TS: i64 = 1706763600;

    lazy_static! {
        static ref FAKE_NOW: DateTime<Utc> = DateTime::from_timestamp(FAKE_NOW_TS, 0).unwrap();
        static ref FAKE_LONG_AGO: DateTime<Utc> =
            DateTime::from_timestamp(FAKE_LONG_AGO_TS, 0).unwrap();
    }

    #[test]
    fn test_creation_timestamp_with_some_value() {
        let spy = SpyCallback::new();
        let creation_timestamp = FAKE_NOW_TS;
        let component = ContextIDComponentInner::new(
            TEST_CONTEXT_ID,
            creation_timestamp,
            spy.callback,
            *FAKE_NOW,
        );

        
        
        assert_eq!(component.context_id, TEST_CONTEXT_ID);
        assert_eq!(component.creation_timestamp.timestamp(), creation_timestamp);
        
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            0,
            "persist() should NOTE have been called"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            0,
            "rotated() should NOT have been called"
        );
    }

    #[test]
    fn test_creation_timestamp_with_zero_value() {
        let spy = SpyCallback::new();
        let component = ContextIDComponentInner::new(TEST_CONTEXT_ID, 0, spy.callback, *FAKE_NOW);

        
        
        
        assert_eq!(component.context_id, TEST_CONTEXT_ID);
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());
        
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            0,
            "rotated() should NOT have been called"
        );
    }

    #[test]
    fn test_empty_initial_context_id() {
        let spy = SpyCallback::new();
        let component = ContextIDComponentInner::new("", 0, spy.callback, *FAKE_NOW);

        
        assert!(Uuid::parse_str(&component.context_id).is_ok());
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            0,
            "rotated() should NOT have been called"
        );
    }

    #[test]
    fn test_empty_initial_context_id_with_creation_date() {
        let spy = SpyCallback::new();
        let component = ContextIDComponentInner::new("", 0, spy.callback, *FAKE_NOW);

        
        assert!(Uuid::parse_str(&component.context_id).is_ok());
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            0,
            "rotated() should NOT have been called"
        );
    }

    #[test]
    fn test_invalid_context_id_with_no_creation_date() {
        let spy = SpyCallback::new();
        let component =
            ContextIDComponentInner::new("something-invalid", 0, spy.callback, *FAKE_NOW);

        
        assert!(Uuid::parse_str(&component.context_id).is_ok());
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());
        
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            0,
            "rotated() should NOT have been called"
        );
    }

    #[test]
    fn test_invalid_context_id_with_creation_date() {
        let spy = SpyCallback::new();
        let component = ContextIDComponentInner::new(
            "something-invalid",
            FAKE_LONG_AGO_TS,
            spy.callback,
            *FAKE_NOW,
        );

        
        assert!(Uuid::parse_str(&component.context_id).is_ok());
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());
        
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            0,
            "rotated() should NOT have been called"
        );
    }

    #[test]
    fn test_context_id_with_invalid_creation_date() {
        let spy = SpyCallback::new();
        let component = ContextIDComponentInner::new(TEST_CONTEXT_ID, -1, spy.callback, *FAKE_NOW);

        
        assert!(Uuid::parse_str(&component.context_id).is_ok());
        assert_ne!(component.context_id, TEST_CONTEXT_ID);

        
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());

        
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            1,
            "rotated() should have been called once"
        );
    }

    #[test]
    fn test_context_id_with_out_of_range_creation_date() {
        let spy = SpyCallback::new();
        
        let huge_secs = i64::MAX;
        let component =
            ContextIDComponentInner::new(TEST_CONTEXT_ID, huge_secs, spy.callback, *FAKE_NOW);

        
        assert!(Uuid::parse_str(&component.context_id).is_ok());
        assert_ne!(component.context_id, TEST_CONTEXT_ID);

        
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());

        
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called once"
        );
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            1,
            "rotated() should have been called once"
        );
    }

    #[test]
    fn test_request_no_rotation() {
        
        let mut component = ContextIDComponentInner::new(
            TEST_CONTEXT_ID,
            FAKE_LONG_AGO_TS,
            Box::new(DefaultContextIdCallback),
            *FAKE_NOW,
        );

        
        assert_eq!(component.context_id, TEST_CONTEXT_ID);
        assert_eq!(component.creation_timestamp, FAKE_LONG_AGO.clone());

        
        
        assert_eq!(
            component.request(0, *FAKE_NOW).unwrap(),
            component.context_id
        );
        assert_eq!(component.creation_timestamp, FAKE_LONG_AGO.clone());
    }

    #[test]
    fn test_request_with_rotation() {
        let spy = SpyCallback::new();
        
        let mut component = ContextIDComponentInner::new(
            TEST_CONTEXT_ID,
            FAKE_LONG_AGO_TS,
            spy.callback,
            *FAKE_NOW,
        );

        
        assert_eq!(component.context_id, TEST_CONTEXT_ID);
        assert_eq!(component.creation_timestamp, FAKE_LONG_AGO.clone());

        
        
        
        
        assert!(Uuid::parse_str(&component.request(2, *FAKE_NOW).unwrap()).is_ok());
        assert_ne!(component.context_id, TEST_CONTEXT_ID);
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());

        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            1,
            "rotated() should have been called"
        );
        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called"
        );
        assert_eq!(
            spy.last_rotated_id.lock().unwrap().as_deref().unwrap(),
            TEST_CONTEXT_ID
        );
    }

    #[test]
    fn test_force_rotation() {
        let spy = SpyCallback::new();

        let mut component = ContextIDComponentInner::new(
            TEST_CONTEXT_ID,
            FAKE_LONG_AGO_TS,
            spy.callback,
            *FAKE_NOW,
        );

        component.force_rotation(*FAKE_NOW);
        assert!(Uuid::parse_str(&component.request(2, *FAKE_NOW).unwrap()).is_ok());
        assert_ne!(component.context_id, TEST_CONTEXT_ID);
        assert_eq!(component.creation_timestamp, FAKE_NOW.clone());
        assert_eq!(
            *spy.rotated_called.lock().unwrap(),
            1,
            "rotated() should have been called"
        );
        assert_eq!(
            spy.last_rotated_id.lock().unwrap().as_deref().unwrap(),
            TEST_CONTEXT_ID
        );
    }

    #[test]
    fn test_accept_braces() {
        
        
        
        let wrapped_context_id = ["{", TEST_CONTEXT_ID, "}"].concat();
        let mut component = ContextIDComponentInner::new(
            &wrapped_context_id,
            0,
            Box::new(DefaultContextIdCallback),
            *FAKE_NOW,
        );

        
        
        assert_eq!(component.context_id, TEST_CONTEXT_ID);
        assert!(Uuid::parse_str(&component.request(0, *FAKE_NOW).unwrap()).is_ok());
    }

    #[test]
    fn test_persist_callback() {
        let spy = SpyCallback::new();

        let mut component = ContextIDComponentInner::new(
            TEST_CONTEXT_ID,
            FAKE_LONG_AGO_TS,
            spy.callback,
            *FAKE_NOW,
        );

        component.force_rotation(*FAKE_NOW);

        assert_eq!(
            *spy.persist_called.lock().unwrap(),
            1,
            "persist() should have been called"
        );

        assert!(
            Uuid::parse_str(spy.last_rotated_id.lock().unwrap().as_deref().unwrap()).is_ok(),
            "persist() should have received a valid context_id string"
        );

        assert_eq!(
            *spy.last_persist_ts.lock().unwrap(),
            Some(FAKE_NOW_TS),
            "persist() should have received the expected creation date"
        );
    }
}
