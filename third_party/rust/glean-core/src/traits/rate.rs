



use crate::{ErrorType, TestGetValue};




pub trait Rate: TestGetValue<Output = crate::Rate> {
    
    
    
    
    
    
    
    
    
    fn add_to_numerator(&self, amount: u32);

    
    
    
    
    
    
    
    
    
    fn add_to_denominator(&self, amount: u32);

    
    
    
    
    
    
    
    
    
    
    
    fn test_get_num_recorded_errors(&self, error: ErrorType) -> u32;
}
