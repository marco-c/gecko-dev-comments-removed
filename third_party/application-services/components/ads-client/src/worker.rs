



use url::Url;

use crate::{
    client::{
        error::{BackgroundWorkerError, ComponentError},
        AdsClientInner, AdsRequestOptionOverride,
    },
    mars::{ad_request::AdPlacementRequest, ReportReason},
    request::RequestQueue,
};
use std::{collections::HashSet, sync::Arc, thread::JoinHandle};

pub const ADS_CLIENT_WORKER_THREAD_NAME: &str = "ads-client.worker";

pub struct BackgroundWorker {
    
    
    
    thread_handle: Option<JoinHandle<()>>,
    request_queue: RequestQueue,
}

impl BackgroundWorker {
    
    pub fn new(inner_client: Arc<AdsClientInner>) -> BackgroundWorker {
        let request_queue = RequestQueue::new();
        let worker_request_queue = request_queue.clone();

        
        
        let Some(worker_thread) = std::thread::Builder::new()
            .name(ADS_CLIENT_WORKER_THREAD_NAME.to_owned())
            .spawn(move || worker(&inner_client, &worker_request_queue)).inspect_err(|err| {
                
                error_support::error!("Failed to create ads-client worker thread `{ADS_CLIENT_WORKER_THREAD_NAME}` with: {err}");
            }).ok()
        else {
            return BackgroundWorker { thread_handle: None, request_queue }
        };

        BackgroundWorker {
            thread_handle: Some(worker_thread),
            request_queue,
        }
    }

    pub fn new_empty() -> BackgroundWorker {
        BackgroundWorker {
            thread_handle: None,
            request_queue: RequestQueue::new(),
        }
    }

    
    pub fn dispatch(&self, request: DispatchRequest) -> Result<(), BackgroundWorkerError> {
        if self.thread_handle.is_some() {
            self.request_queue.push_request(request);
            Ok(())
        } else {
            Err(BackgroundWorkerError::Closed)
        }
    }
}


fn worker(inner_client: &Arc<AdsClientInner>, request_queue: &RequestQueue) {
    loop {
        let available = request_queue.wait_available(None);
        if available {
            if let Some(request) = request_queue.next() {
                
                if let Err(e) = request.handle_request(Arc::clone(inner_client)) {
                    error_support::warn!("ads-client background request failed: {e}");
                }
            }
        }
    }
}




#[derive(Clone, Debug, PartialEq)]
pub struct DispatchRequest {
    request_type: DispatchRequestType,
    option_overrides: AdsRequestOptionOverride,
}



#[derive(Clone, Debug, PartialEq)]
pub enum DispatchRequestType {
    RecordClick {
        url: Url,
    },
    RecordImpression {
        url: Url,
    },
    ReportAd {
        url: Url,
        reason: ReportReason,
    },
    RequestAds {
        ad_requests: HashSet<AdPlacementRequest>,
    },
}

impl DispatchRequest {
    pub fn new(
        request_type: DispatchRequestType,
        option_overrides: Option<AdsRequestOptionOverride>,
    ) -> DispatchRequest {
        DispatchRequest {
            request_type,
            option_overrides: option_overrides.unwrap_or_default(),
        }
    }

    
    
    pub fn handle_request(
        self,
        ads_client_inner: Arc<AdsClientInner>,
    ) -> Result<(), ComponentError> {
        match self.request_type {
            DispatchRequestType::RecordClick { url } => {
                ads_client_inner.record_click(url, self.option_overrides.ohttp)?
            }
            DispatchRequestType::ReportAd { url, reason } => {
                ads_client_inner.report_ad(url, reason, self.option_overrides.ohttp)?
            }
            DispatchRequestType::RecordImpression { url } => {
                ads_client_inner.record_impression(url, self.option_overrides.ohttp)?
            }
            DispatchRequestType::RequestAds { ad_requests } => {
                ads_client_inner.prefetch_ads_request(
                    ad_requests.into_iter().collect(),
                    self.option_overrides,
                )?;
            }
        }
        Ok(())
    }
}
