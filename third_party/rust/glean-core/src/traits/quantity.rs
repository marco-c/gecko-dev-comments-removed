



use crate::{ErrorType, TestGetValue};





pub trait Quantity: TestGetValue<Output = u64> {
    
    
    
    
    
    
    
    
    
    fn set(&self, value: u64);

    
    
    
    
    
    
    
    
    
    
    
    fn test_get_num_recorded_errors(&self, error: ErrorType) -> u32;
}
