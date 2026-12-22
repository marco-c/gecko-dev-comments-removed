



pub mod android;
mod devicectl;
#[cfg(test)]
mod helpers;
pub mod ios;

use serde_json::Value;

pub use crate::protocol::android::AndroidApp;
pub use crate::protocol::ios::IosApp;





#[derive(Clone, Debug, Default)]
pub struct LaunchProtocol<'a> {
    
    pub reset_db: bool,

    
    
    pub log_state: bool,

    
    pub action: Option<LaunchAction<'a>>,
}


#[derive(Clone, Debug)]
pub enum LaunchAction<'a> {
    
    
    SetExperiments(&'a Value),

    
    EvalJexl(&'a str),
}

impl<'a> LaunchProtocol<'a> {
    pub fn setting_experiments(experiments: &'a Value) -> Self {
        Self {
            action: Some(LaunchAction::SetExperiments(experiments)),
            ..Default::default()
        }
    }

    pub fn evaluating_jexl(jexl_expression: &'a str) -> Self {
        Self {
            action: Some(LaunchAction::EvalJexl(jexl_expression)),
            ..Default::default()
        }
    }

    pub fn logging_state(self, log_state: bool) -> Self {
        Self { log_state, ..self }
    }

    pub fn resetting_db(self, reset_db: bool) -> Self {
        Self { reset_db, ..self }
    }

    pub fn has_actions(&self) -> bool {
        self.reset_db || self.log_state || self.action.is_some()
    }
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum LaunchableApp {
    Android(AndroidApp),
    Ios(IosApp),
}
