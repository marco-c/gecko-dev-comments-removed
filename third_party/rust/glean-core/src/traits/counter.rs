



use crate::{ErrorType, TestGetValue};





pub trait Counter: TestGetValue<Output = u32> {
    
    
    
    
    
    
    
    
    
    fn add(&self, amount: u32);

    
    
    
    
    
    
    
    
    
    
    
    fn test_get_num_recorded_errors(&self, error: ErrorType) -> u32;
}
