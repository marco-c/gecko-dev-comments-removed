



use crate::{DistributionData, ErrorType, TestGetValue};






pub trait CustomDistribution: TestGetValue<Output = DistributionData> {
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    fn accumulate_samples(&self, samples: Vec<u64>);

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    fn accumulate_single_sample(&self, sample: u64);

    
    
    
    
    
    
    
    
    
    
    
    fn test_get_num_recorded_errors(&self, error: ErrorType) -> u32;
}
