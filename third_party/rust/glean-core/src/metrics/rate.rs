



use crate::common_metric_data::CommonMetricDataInternal;
use crate::error_recording::{test_get_num_recorded_errors, ErrorType};
use crate::metrics::Metric;
use crate::metrics::MetricType;
use crate::Glean;
use crate::{CommonMetricData, TestGetValue};


#[derive(Debug, Clone, Eq, PartialEq)]
pub struct Rate {
    
    pub numerator: u32,
    
    pub denominator: u32,
}

impl From<(u32, u32)> for Rate {
    fn from((num, den): (u32, u32)) -> Self {
        Self {
            numerator: num,
            denominator: den,
        }
    }
}








#[derive(Clone, Debug)]
pub struct RateMetric {
    meta: CommonMetricDataInternal,
}

impl MetricType for RateMetric {
    fn meta(&self) -> &CommonMetricDataInternal {
        &self.meta
    }
}





impl RateMetric {
    
    pub fn new(meta: CommonMetricData) -> Self {
        Self { meta: meta.into() }
    }

    
    
    
    
    
    
    pub fn add_to_numerator(&self, amount: u32) {
        let metric = self.clone();
        crate::launch_with_glean(move |glean| metric.add_to_numerator_sync(glean, amount))
    }

    #[doc(hidden)]
    pub fn add_to_numerator_sync(&self, glean: &Glean, amount: u32) {
        if !self.should_record(glean) {
            return;
        }

        glean
            .storage()
            .record_with(glean, &self.meta, |old_value| match old_value {
                Some(Metric::Rate(num, den)) => Metric::Rate(num.saturating_add(amount), den),
                _ => Metric::Rate(amount, 0), 
            });
    }

    
    
    
    
    
    pub fn add_to_denominator(&self, amount: u32) {
        let metric = self.clone();
        crate::launch_with_glean(move |glean| metric.add_to_denominator_sync(glean, amount))
    }

    #[doc(hidden)]
    pub fn add_to_denominator_sync(&self, glean: &Glean, amount: u32) {
        if !self.should_record(glean) {
            return;
        }

        glean
            .storage()
            .record_with(glean, &self.meta, |old_value| match old_value {
                Some(Metric::Rate(num, den)) => Metric::Rate(num, den.saturating_add(amount)),
                _ => Metric::Rate(0, amount),
            });
    }

    
    #[doc(hidden)]
    pub fn get_value<'a, S: Into<Option<&'a str>>>(
        &self,
        glean: &Glean,
        ping_name: S,
    ) -> Option<Rate> {
        let queried_ping_name = ping_name
            .into()
            .unwrap_or_else(|| &self.meta().inner.send_in_pings[0]);

        match glean.storage().get_metric(
            #[cfg(not(feature = "sqlite"))]
            glean,
            self.meta(),
            queried_ping_name,
        ) {
            Some(Metric::Rate(n, d)) => Some((n, d).into()),
            _ => None,
        }
    }

    
    
    
    
    
    
    
    
    
    
    
    pub fn test_get_num_recorded_errors(&self, error: ErrorType) -> u32 {
        crate::block_on_dispatcher();

        crate::core::with_glean(|glean| {
            test_get_num_recorded_errors(glean, self.meta(), error).unwrap_or(0)
        })
    }
}

impl TestGetValue for RateMetric {
    type Output = Rate;

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    fn test_get_value(&self, ping_name: Option<String>) -> Option<Rate> {
        crate::block_on_dispatcher();
        crate::core::with_glean(|glean| self.get_value(glean, ping_name.as_deref()))
    }
}
