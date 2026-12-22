











use std::collections::btree_map::Entry;
use std::collections::{BTreeMap, HashMap};

use chrono::Utc;
use malloc_size_of_derive::MallocSizeOf;
use once_cell::sync::Lazy;
use serde::{Deserialize, Serialize};

use crate::common_metric_data::CommonMetricDataInternal;
use crate::event_database::RecordedEvent;
use crate::metrics::{EventMetric, MetricType, TextMetric};
use crate::session::EventSessionContext;
use crate::storage::INTERNAL_STORAGE;
use crate::{CommonMetricData, Glean, Lifetime};


const FLOW_STATE_METRIC_NAME: &str = "flows#state";


#[derive(Debug, Clone, Copy, PartialEq, Eq, MallocSizeOf)]
pub enum FlowRole {
    
    Start,
    
    End,
    
    Member,
}


#[derive(Debug, Clone, PartialEq, Eq, MallocSizeOf)]
pub struct FlowDefinition {
    
    pub name: String,
    
    
    pub events: HashMap<String, FlowRole>,
    
    
    pub auto_close_timeout_ms: Option<u64>,
    
    pub disabled: bool,
}


#[derive(Debug, Clone, PartialEq, Eq, Deserialize, Serialize, MallocSizeOf)]
pub struct FlowEntry {
    
    pub name: String,
    
    pub seq: u64,
}




#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash, MallocSizeOf)]
pub(crate) struct FlowId(usize);


#[derive(Debug, MallocSizeOf)]
pub(crate) struct RegisteredFlow {
    pub(crate) name: String,
    pub(crate) auto_close_timeout_ms: Option<u64>,
    pub(crate) disabled: bool,
}




#[derive(Debug, Default, PartialEq, Eq, MallocSizeOf)]
pub(crate) struct EventFlows {
    
    pub(crate) member_of: Vec<FlowId>,
    
    pub(crate) starts: Vec<FlowId>,
    
    pub(crate) ends: Vec<FlowId>,
}




#[derive(Debug, Default, MallocSizeOf)]
pub(crate) struct FlowRegistry {
    
    flows: Vec<RegisteredFlow>,
    
    index: HashMap<String, EventFlows>,
}

impl FlowRegistry {
    
    
    
    
    
    
    
    
    
    
    
    pub(crate) fn new(definitions: &[FlowDefinition]) -> Self {
        let mut definitions: Vec<&FlowDefinition> = definitions.iter().collect();
        
        definitions.sort_by(|a, b| a.name.cmp(&b.name));
        definitions.dedup_by(|later, earlier| {
            let duplicate = later.name == earlier.name;
            if duplicate {
                log::error!(
                    "Flow '{}' is defined more than once. Ignoring all but the first definition.",
                    later.name
                );
            }
            duplicate
        });

        let mut flows = Vec::with_capacity(definitions.len());
        let mut index: HashMap<String, EventFlows> = HashMap::new();
        for (i, definition) in definitions.into_iter().enumerate() {
            let id = FlowId(i);
            flows.push(RegisteredFlow {
                name: definition.name.clone(),
                auto_close_timeout_ms: definition.auto_close_timeout_ms,
                disabled: definition.disabled,
            });

            for (event, role) in &definition.events {
                let entry = index.entry(event.clone()).or_default();
                entry.member_of.push(id);
                match role {
                    FlowRole::Start => entry.starts.push(id),
                    FlowRole::End => entry.ends.push(id),
                    FlowRole::Member => {}
                }
            }
        }

        Self { flows, index }
    }

    
    #[cfg(test)]
    pub(crate) fn is_empty(&self) -> bool {
        self.flows.is_empty()
    }

    
    
    
    
    
    pub(crate) fn lookup_metric(&self, meta: &CommonMetricDataInternal) -> Option<&EventFlows> {
        if self.index.is_empty() {
            return None;
        }
        self.index.get(&meta.base_identifier())
    }

    
    pub(crate) fn lookup(&self, identifier: &str) -> Option<&EventFlows> {
        if self.index.is_empty() {
            return None;
        }
        self.index.get(identifier)
    }

    
    pub(crate) fn flow(&self, id: FlowId) -> &RegisteredFlow {
        &self.flows[id.0]
    }

    
    pub(crate) fn names(&self) -> impl Iterator<Item = &str> {
        self.flows.iter().map(|flow| flow.name.as_str())
    }

    
    pub(crate) fn find(&self, name: &str) -> Option<FlowId> {
        self.flows
            .binary_search_by(|flow| flow.name.as_str().cmp(name))
            .ok()
            .map(FlowId)
    }
}


#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub(crate) struct ActiveInstance {
    
    pub(crate) seq: u64,
    
    
    
    pub(crate) opened_at_ms: i64,
}


#[derive(Debug, Default)]
pub(crate) struct FlowState {
    
    pub(crate) active: BTreeMap<FlowId, ActiveInstance>,
    
    pub(crate) next_seq: u64,
}

impl FlowState {
    
    
    
    
    
    
    fn open(&mut self, flow: FlowId, now_ms: i64) -> bool {
        let Entry::Vacant(entry) = self.active.entry(flow) else {
            return false;
        };
        entry.insert(ActiveInstance {
            seq: self.next_seq,
            opened_at_ms: now_ms,
        });
        self.next_seq += 1;
        true
    }

    
    
    
    fn take_expired(
        &mut self,
        registry: &FlowRegistry,
        candidates: &[FlowId],
        now_ms: i64,
    ) -> Vec<(FlowId, u64)> {
        let expired_flows: Vec<FlowId> = candidates
            .iter()
            .copied()
            .filter(|flow| {
                let Some(instance) = self.active.get(flow) else {
                    return false;
                };
                registry
                    .flow(*flow)
                    .auto_close_timeout_ms
                    .is_some_and(|timeout| {
                        let timeout = i64::try_from(timeout).unwrap_or(i64::MAX);
                        now_ms.saturating_sub(instance.opened_at_ms) >= timeout
                    })
            })
            .collect();
        let mut expired: Vec<(FlowId, u64)> = expired_flows
            .into_iter()
            .filter_map(|flow| self.active.remove(&flow).map(|i| (flow, i.seq)))
            .collect();
        expired.sort_by_key(|a| std::cmp::Reverse(a.1));
        expired
    }
}

fn now_ms() -> i64 {
    Utc::now().timestamp_millis()
}


#[derive(Debug, Clone, Copy)]
pub(crate) enum FlowEndReason<'a> {
    
    Exit {
        
        terminating_event: &'a str,
    },
    
    Timeout,
    
    SessionEnd,
    
    Abnormal {
        
        session_id: &'a str,
    },
}

impl FlowEndReason<'_> {
    fn as_str(&self) -> &'static str {
        match self {
            FlowEndReason::Exit { .. } => "exit",
            FlowEndReason::Timeout => "timeout",
            FlowEndReason::SessionEnd => "session_end",
            FlowEndReason::Abnormal { .. } => "abnormal",
        }
    }
}












pub(crate) fn lookup<'a>(glean: &'a Glean, metric: &EventMetric) -> Option<&'a EventFlows> {
    let meta = metric.meta();
    if !glean.is_upload_enabled() || !meta.inner.in_session || !glean.session_manager().is_active()
    {
        return None;
    }
    glean.flow_registry.lookup_metric(meta)
}








pub(crate) fn open_instances(glean: &Glean, event_flows: &EventFlows) {
    if event_flows.starts.is_empty() {
        return;
    }
    let would_open: Vec<FlowId> = {
        let state = glean.flow_state.lock().unwrap();
        event_flows
            .starts
            .iter()
            .copied()
            .filter(|flow| !state.active.contains_key(flow))
            .collect()
    };
    if would_open.is_empty() {
        return;
    }
    let to_open = enabled(glean, would_open);
    if to_open.is_empty() {
        return;
    }

    let now = now_ms();
    let mut state = glean.flow_state.lock().unwrap();
    
    let mut opened = false;
    for flow in to_open {
        opened |= state.open(flow, now);
    }
    if opened {
        persist(glean, &state);
    }
}



fn enabled(glean: &Glean, flows: Vec<FlowId>) -> Vec<FlowId> {
    let remote = glean.remote_settings_config.lock().unwrap();
    flows
        .into_iter()
        .filter(|flow| {
            let flow = glean.flow_registry.flow(*flow);
            remote
                .flows_enabled
                .get(&flow.name)
                .copied()
                .unwrap_or(!flow.disabled)
        })
        .collect()
}






pub(crate) fn count_not_started(glean: &Glean, metric: &EventMetric) {
    let meta = metric.meta();
    if !meta.inner.in_session || glean.session_manager().is_active() {
        return;
    }
    let Some(event_flows) = glean.flow_registry.lookup_metric(meta) else {
        return;
    };
    if event_flows.starts.is_empty() {
        return;
    }
    for flow in enabled(glean, event_flows.starts.clone()) {
        glean
            .additional_metrics
            .flows_not_started
            .get(&glean.flow_registry.flow(flow).name)
            .add_sync(glean, 1);
    }
}



pub(crate) fn boundary_events_disabled<'a>(
    registry: &'a FlowRegistry,
    metrics_enabled: &'a HashMap<String, bool>,
) -> Vec<(&'a str, Vec<&'a str>)> {
    let mut disabled: Vec<(&str, Vec<&str>)> = metrics_enabled
        .iter()
        .filter_map(|(event, enabled)| {
            if *enabled {
                return None;
            }
            let flows = registry.lookup(event)?;
            let mut names: Vec<&str> = flows
                .starts
                .iter()
                .chain(&flows.ends)
                .map(|flow| registry.flow(*flow).name.as_str())
                .collect();
            if names.is_empty() {
                return None;
            }
            names.sort_unstable();
            names.dedup();
            Some((event.as_str(), names))
        })
        .collect();
    disabled.sort_unstable();
    disabled
}












pub(crate) fn close_expired_for_event(
    glean: &Glean,
    event_flows: &EventFlows,
    timestamp: u64,
) -> bool {
    close_expired(glean, Some(&event_flows.member_of), timestamp)
}







pub(crate) fn close_all_expired(glean: &Glean) -> bool {
    if !glean.session_manager().is_active() {
        return false;
    }
    close_expired(glean, None, crate::get_timestamp_ms())
}



fn close_expired(glean: &Glean, candidates: Option<&[FlowId]>, timestamp: u64) -> bool {
    let expired = {
        let mut state = glean.flow_state.lock().unwrap();
        if state.active.is_empty() {
            return false;
        }
        let all: Vec<FlowId>;
        let candidates = match candidates {
            Some(candidates) => candidates,
            None => {
                all = state.active.keys().copied().collect();
                &all
            }
        };
        let expired = state.take_expired(&glean.flow_registry, candidates, now_ms());
        if !expired.is_empty() {
            persist(glean, &state);
        }
        expired
    };

    let mut submitted = false;
    for (flow, seq) in expired {
        submitted |= record_flow_end(
            glean,
            &glean.flow_registry.flow(flow).name,
            seq,
            FlowEndReason::Timeout,
            timestamp,
        );
    }
    submitted
}




pub(crate) fn active_entries(glean: &Glean, event_flows: &EventFlows) -> Vec<FlowEntry> {
    let state = glean.flow_state.lock().unwrap();
    event_flows
        .member_of
        .iter()
        .filter_map(|id| {
            state.active.get(id).map(|instance| FlowEntry {
                name: glean.flow_registry.flow(*id).name.clone(),
                seq: instance.seq,
            })
        })
        .collect()
}









pub(crate) fn close_instances(
    glean: &Glean,
    event_flows: &EventFlows,
    metric: &EventMetric,
    timestamp: u64,
) -> bool {
    if event_flows.ends.is_empty() {
        return false;
    }
    let closed: Vec<(FlowId, u64)> = {
        let mut state = glean.flow_state.lock().unwrap();
        let closed: Vec<(FlowId, u64)> = event_flows
            .ends
            .iter()
            .filter_map(|flow| state.active.remove(flow).map(|i| (*flow, i.seq)))
            .collect();
        if !closed.is_empty() {
            persist(glean, &state);
        }
        closed
    };
    if closed.is_empty() {
        return false;
    }

    let terminating_event = metric.meta().base_identifier();
    let mut submitted = false;
    for (flow, seq) in closed {
        submitted |= record_flow_end(
            glean,
            &glean.flow_registry.flow(flow).name,
            seq,
            FlowEndReason::Exit {
                terminating_event: &terminating_event,
            },
            timestamp,
        );
    }
    submitted
}






pub(crate) fn close_all_at_session_end(glean: &Glean) {
    close_all_expired(glean);
    let mut closed: Vec<(FlowId, u64)> = {
        let mut state = glean.flow_state.lock().unwrap();
        std::mem::take(&mut state.active)
            .into_iter()
            .map(|(flow, instance)| (flow, instance.seq))
            .collect()
    };
    clear_persisted(glean);
    
    closed.sort_by_key(|a| std::cmp::Reverse(a.1));
    for (flow, seq) in closed {
        record_flow_end(
            glean,
            &glean.flow_registry.flow(flow).name,
            seq,
            FlowEndReason::SessionEnd,
            crate::get_timestamp_ms(),
        );
    }
}




pub(crate) fn reset_for_new_session(glean: &Glean) {
    *glean.flow_state.lock().unwrap() = FlowState::default();
    clear_persisted(glean);
}







pub(crate) fn restore(glean: &Glean, session_id: &str) {
    let Some(persisted) = read_persisted(glean) else {
        return;
    };
    if persisted.session_id != session_id {
        clear_persisted(glean);
        return;
    }
    
    
    
    if !glean.session_manager().sampled_in() {
        log::info!("Discarding persisted flow instances of a now sampled-out session");
        clear_persisted(glean);
        return;
    }

    let persisted_count = persisted.instances.len();
    let mut state = FlowState {
        active: BTreeMap::new(),
        next_seq: persisted.next_seq,
    };
    for instance in persisted.instances {
        if instance.session_id != session_id {
            continue;
        }
        match glean.flow_registry.find(&instance.flow_name) {
            Some(flow) => {
                state.active.insert(
                    flow,
                    ActiveInstance {
                        seq: instance.flow_seq,
                        opened_at_ms: instance.opened_at_ms,
                    },
                );
            }
            None => log::info!(
                "Discarding persisted instance of flow '{}', which is no longer registered",
                instance.flow_name
            ),
        }
    }
    if state.active.len() != persisted_count {
        persist(glean, &state);
    }
    *glean.flow_state.lock().unwrap() = state;
}








pub(crate) fn recover_abnormal(glean: &Glean) {
    if let Some(persisted) = read_persisted(glean) {
        let mut instances = persisted.instances;
        
        instances.sort_by_key(|a| std::cmp::Reverse(a.flow_seq));
        for instance in instances {
            if glean.flow_registry.find(&instance.flow_name).is_none() {
                continue;
            }
            record_flow_end(
                glean,
                &instance.flow_name,
                instance.flow_seq,
                FlowEndReason::Abnormal {
                    session_id: &instance.session_id,
                },
                crate::get_timestamp_ms(),
            );
        }
    }
    *glean.flow_state.lock().unwrap() = FlowState::default();
    clear_persisted(glean);
}



pub(crate) fn discard_persisted(glean: &Glean) {
    *glean.flow_state.lock().unwrap() = FlowState::default();
    clear_persisted(glean);
}


#[derive(Debug, Serialize, Deserialize, PartialEq, Eq)]
struct PersistedFlowState {
    
    session_id: String,
    next_seq: u64,
    instances: Vec<PersistedInstance>,
}


#[derive(Debug, Serialize, Deserialize, PartialEq, Eq)]
struct PersistedInstance {
    flow_name: String,
    flow_seq: u64,
    
    session_id: String,
    opened_at_ms: i64,
}

fn make_flow_state_metric() -> TextMetric {
    TextMetric::new(CommonMetricData {
        name: FLOW_STATE_METRIC_NAME.into(),
        category: String::new(),
        send_in_pings: vec![INTERNAL_STORAGE.into()],
        lifetime: Lifetime::User,
        ..Default::default()
    })
}




fn persist(glean: &Glean, state: &FlowState) {
    
    if glean.data_store.is_none() {
        return;
    }
    let Some(session_id) = glean.session_manager().session_id() else {
        return;
    };
    let session_id = session_id.to_string();
    let persisted = PersistedFlowState {
        session_id: session_id.clone(),
        next_seq: state.next_seq,
        instances: state
            .active
            .iter()
            .map(|(flow, instance)| PersistedInstance {
                flow_name: glean.flow_registry.flow(*flow).name.clone(),
                flow_seq: instance.seq,
                session_id: session_id.clone(),
                opened_at_ms: instance.opened_at_ms,
            })
            .collect(),
    };
    
    let json = serde_json::to_string(&persisted).unwrap();
    make_flow_state_metric().set_sync(glean, json);
}


fn read_persisted(glean: &Glean) -> Option<PersistedFlowState> {
    glean.data_store.as_ref()?;
    let json = make_flow_state_metric().get_value(glean, INTERNAL_STORAGE)?;
    if json.is_empty() {
        return None;
    }
    match serde_json::from_str(&json) {
        Ok(persisted) => Some(persisted),
        Err(e) => {
            log::warn!("Discarding unreadable persisted flow state: {e}");
            None
        }
    }
}


fn clear_persisted(glean: &Glean) {
    if glean.data_store.is_none() {
        return;
    }
    make_flow_state_metric().set_sync(glean, "");
}



static FLOW_END_META: Lazy<CommonMetricDataInternal> = Lazy::new(|| {
    CommonMetricData {
        name: "flow_end".into(),
        category: "glean".into(),
        send_in_pings: vec!["events".into()],
        lifetime: Lifetime::Ping,
        ..Default::default()
    }
    .into()
});













pub(crate) fn record_flow_end(
    glean: &Glean,
    flow_name: &str,
    flow_seq: u64,
    reason: FlowEndReason,
    timestamp: u64,
) -> bool {
    let mut extra = HashMap::new();
    extra.insert("flow_name".to_string(), flow_name.to_string());
    extra.insert("flow_seq".to_string(), flow_seq.to_string());
    extra.insert("reason".to_string(), reason.as_str().to_string());
    let ctx = match reason {
        FlowEndReason::Exit { terminating_event } => {
            extra.insert(
                "terminating_event".to_string(),
                terminating_event.to_string(),
            );
            glean.session_manager().compute_event_context()
        }
        FlowEndReason::Abnormal { session_id } => {
            extra.insert("session_id".to_string(), session_id.to_string());
            EventSessionContext::OutOfSession
        }
        FlowEndReason::Timeout | FlowEndReason::SessionEnd => {
            glean.session_manager().compute_event_context()
        }
    };
    glean.maybe_inject_glean_timestamp(&mut extra);

    glean.event_storage().record(
        glean,
        &FLOW_END_META,
        timestamp,
        Some(extra),
        ctx,
        Vec::new(),
    )
}








pub(crate) fn test_get_flow_ends(glean: &Glean) -> Option<Vec<RecordedEvent>> {
    let mut events = glean
        .event_storage()
        .test_get_value(&FLOW_END_META, "events")?;
    
    
    for event in &mut events {
        if let Some(extra) = &mut event.extra {
            extra.remove("glean_timestamp");
        }
    }
    Some(events)
}

#[cfg(test)]
mod test {
    use super::*;
    use crate::session::SessionMode;
    use crate::{CommonMetricData, InternalConfiguration, Lifetime};

    fn definition(name: &str, events: &[(&str, FlowRole)]) -> FlowDefinition {
        FlowDefinition {
            name: name.into(),
            events: events.iter().map(|(e, r)| (e.to_string(), *r)).collect(),
            auto_close_timeout_ms: None,
            disabled: false,
        }
    }

    fn names(registry: &FlowRegistry, ids: &[FlowId]) -> Vec<String> {
        ids.iter()
            .map(|id| registry.flow(*id).name.clone())
            .collect()
    }

    #[test]
    fn no_definitions_gives_an_empty_registry() {
        let registry = FlowRegistry::new(&[]);
        assert!(registry.is_empty());
        assert!(registry.index.is_empty());
        assert!(registry.lookup("onboarding.started").is_none());
        assert!(registry.find("onboarding").is_none());
    }

    #[test]
    fn index_records_membership_and_boundary_roles() {
        let registry = FlowRegistry::new(&[definition(
            "onboarding",
            &[
                ("onboarding.started", FlowRole::Start),
                ("onboarding.finished", FlowRole::End),
                ("onboarding.card_shown", FlowRole::Member),
            ],
        )]);
        let onboarding = registry.find("onboarding").unwrap();

        let started = registry.lookup("onboarding.started").unwrap();
        assert_eq!(vec![onboarding], started.member_of);
        assert_eq!(vec![onboarding], started.starts);
        assert!(started.ends.is_empty());

        let finished = registry.lookup("onboarding.finished").unwrap();
        assert_eq!(vec![onboarding], finished.member_of);
        assert!(finished.starts.is_empty());
        assert_eq!(vec![onboarding], finished.ends);

        let card_shown = registry.lookup("onboarding.card_shown").unwrap();
        assert_eq!(vec![onboarding], card_shown.member_of);
        assert!(card_shown.starts.is_empty());
        assert!(card_shown.ends.is_empty());

        assert!(registry.lookup("settings.opened").is_none());
    }

    #[test]
    fn index_lists_are_in_name_order_regardless_of_definition_order() {
        let shared = "app.opened";
        let registry = FlowRegistry::new(&[
            definition("zeta", &[(shared, FlowRole::Start)]),
            definition("alpha", &[(shared, FlowRole::Member)]),
            definition("mu", &[(shared, FlowRole::Start)]),
        ]);

        let flows = registry.lookup(shared).unwrap();
        assert_eq!(
            vec!["alpha", "mu", "zeta"],
            names(&registry, &flows.member_of)
        );
        assert_eq!(vec!["mu", "zeta"], names(&registry, &flows.starts));
        assert!(flows.ends.is_empty());
    }

    #[test]
    fn duplicate_flow_names_keep_the_first_definition() {
        let mut first = definition("onboarding", &[("onboarding.started", FlowRole::Start)]);
        first.auto_close_timeout_ms = Some(1000);
        let second = definition("onboarding", &[("other.started", FlowRole::Start)]);

        let registry = FlowRegistry::new(&[first, second]);
        let id = registry.find("onboarding").unwrap();
        assert_eq!(Some(1000), registry.flow(id).auto_close_timeout_ms);
        assert!(registry.lookup("onboarding.started").is_some());
        assert!(registry.lookup("other.started").is_none());
    }

    #[test]
    fn registered_flow_carries_its_settings() {
        let mut def = definition("onboarding", &[("onboarding.started", FlowRole::Start)]);
        def.auto_close_timeout_ms = Some(45 * 60 * 1000);
        def.disabled = true;

        let registry = FlowRegistry::new(&[def]);
        let flow = registry.flow(registry.find("onboarding").unwrap());
        assert_eq!("onboarding", flow.name);
        assert_eq!(Some(45 * 60 * 1000), flow.auto_close_timeout_ms);
        assert!(flow.disabled);
    }

    
    
    

    fn glean_with_flows(flows: Vec<FlowDefinition>) -> (Glean, tempfile::TempDir) {
        let dir = tempfile::tempdir().unwrap();
        let cfg = test_cfg(&dir, flows);
        (Glean::new(cfg, None).unwrap(), dir)
    }

    fn test_cfg(dir: &tempfile::TempDir, flows: Vec<FlowDefinition>) -> InternalConfiguration {
        InternalConfiguration {
            data_path: dir.path().display().to_string(),
            application_id: "org.mozilla.glean.test.app".into(),
            language_binding_name: "Rust".into(),
            upload_enabled: true,
            max_events: None,
            delay_ping_lifetime_io: false,
            app_build: "Unknown".into(),
            use_core_mps: false,
            trim_data_to_registered_pings: false,
            log_level: None,
            rate_limit: None,
            enable_event_timestamps: false,
            experimentation_id: None,
            enable_internal_pings: true,
            ping_schedule: Default::default(),
            ping_lifetime_threshold: 0,
            ping_lifetime_max_time: 0,
            max_pending_pings_count: None,
            max_pending_pings_directory_size: None,
            max_recoverable_failures: None,
            max_wait_attempts: None,
            max_ping_body_size: None,
            session_mode: SessionMode::Manual,
            session_sample_rate: 1.0,
            session_inactivity_timeout_ms: 0,
            events_ping_acceleration_factor: None,
            enable_store_submitted_pings: false,
            flows,
        }
    }

    fn event(category: &str, name: &str, in_session: bool) -> EventMetric {
        EventMetric::new(
            CommonMetricData {
                category: category.into(),
                name: name.into(),
                send_in_pings: vec!["events".into()],
                lifetime: Lifetime::Ping,
                in_session,
                ..Default::default()
            },
            vec![],
        )
    }

    
    fn activate(glean: &Glean, flow: &str, seq: u64) {
        let id = glean.flow_registry.find(flow).unwrap();
        glean.flow_state.lock().unwrap().active.insert(
            id,
            ActiveInstance {
                seq,
                opened_at_ms: now_ms(),
            },
        );
    }

    
    fn record_and_get_flows(glean: &Glean, metric: &EventMetric) -> Vec<FlowEntry> {
        metric.record_sync(glean, 0, HashMap::new(), 0);
        metric
            .get_value(glean, "events")
            .expect("event should be recorded")
            .pop()
            .unwrap()
            .flows
    }

    fn entry(name: &str, seq: u64) -> FlowEntry {
        FlowEntry {
            name: name.into(),
            seq,
        }
    }

    fn onboarding_and_checkout() -> Vec<FlowDefinition> {
        vec![
            definition(
                "onboarding",
                &[
                    ("onboarding.started", FlowRole::Start),
                    ("app.card_shown", FlowRole::Member),
                    ("app.settings_toggled", FlowRole::Member),
                ],
            ),
            definition(
                "checkout",
                &[
                    ("checkout.started", FlowRole::Start),
                    ("app.card_shown", FlowRole::Member),
                ],
            ),
        ]
    }

    #[test]
    fn member_event_is_tagged_with_its_active_flow() {
        let (mut glean, _t) = glean_with_flows(onboarding_and_checkout());
        glean.session_start();
        activate(&glean, "onboarding", 0);

        let flows = record_and_get_flows(&glean, &event("app", "settings_toggled", true));
        assert_eq!(vec![entry("onboarding", 0)], flows);
    }

    #[test]
    fn member_event_is_not_tagged_when_its_flow_is_not_active() {
        let (mut glean, _t) = glean_with_flows(onboarding_and_checkout());
        glean.session_start();
        
        activate(&glean, "checkout", 0);

        let flows = record_and_get_flows(&glean, &event("app", "settings_toggled", true));
        assert!(flows.is_empty());
    }

    #[test]
    fn event_in_several_active_flows_has_entries_in_name_order() {
        let (mut glean, _t) = glean_with_flows(onboarding_and_checkout());
        glean.session_start();
        activate(&glean, "onboarding", 1);
        activate(&glean, "checkout", 0);

        let flows = record_and_get_flows(&glean, &event("app", "card_shown", true));
        assert_eq!(vec![entry("checkout", 0), entry("onboarding", 1)], flows);
    }

    #[test]
    fn event_named_by_no_flow_is_not_tagged() {
        let (mut glean, _t) = glean_with_flows(onboarding_and_checkout());
        glean.session_start();
        activate(&glean, "onboarding", 0);
        activate(&glean, "checkout", 0);

        let flows = record_and_get_flows(&glean, &event("settings", "opened", true));
        assert!(flows.is_empty());
    }

    #[test]
    fn out_of_session_event_is_not_tagged_even_if_a_flow_names_it() {
        let (mut glean, _t) = glean_with_flows(onboarding_and_checkout());
        glean.session_start();
        activate(&glean, "onboarding", 0);

        let flows = record_and_get_flows(&glean, &event("app", "settings_toggled", false));
        assert!(flows.is_empty());
    }

    #[test]
    fn event_is_not_tagged_between_sessions() {
        let (glean, _t) = glean_with_flows(onboarding_and_checkout());
        activate(&glean, "onboarding", 0);

        let flows = record_and_get_flows(&glean, &event("app", "settings_toggled", true));
        assert!(flows.is_empty());
    }

    #[test]
    fn flows_are_serialized_on_tagged_events_and_omitted_otherwise() {
        let (mut glean, _t) = glean_with_flows(onboarding_and_checkout());
        glean.session_start();
        activate(&glean, "onboarding", 3);

        event("app", "settings_toggled", true).record_sync(&glean, 0, HashMap::new(), 0);
        event("settings", "opened", true).record_sync(&glean, 0, HashMap::new(), 0);

        let json = glean
            .event_storage()
            .snapshot_as_json(&glean, "events", false)
            .unwrap();
        let events = json.as_array().unwrap();
        let find = |category: &str, name: &str| {
            events
                .iter()
                .find(|e| e["category"] == category && e["name"] == name)
                .unwrap()
                .clone()
        };
        assert_eq!(
            serde_json::json!([{"name": "onboarding", "seq": 3}]),
            find("app", "settings_toggled")["flows"]
        );
        assert!(find("settings", "opened").get("flows").is_none());
    }

    #[test]
    fn stored_events_without_flows_deserialize_with_no_flows() {
        let event: RecordedEvent =
            serde_json::from_str(r#"{"timestamp": 0, "category": "app", "name": "opened"}"#)
                .unwrap();
        assert!(event.flows.is_empty());
    }

    
    
    

    
    fn onboarding() -> FlowDefinition {
        definition(
            "onboarding",
            &[
                ("onboarding.started", FlowRole::Start),
                ("onboarding.finished", FlowRole::End),
                ("onboarding.dismissed", FlowRole::End),
                ("onboarding.card_shown", FlowRole::Member),
                ("onboarding.permission_prompted", FlowRole::Member),
            ],
        )
    }

    fn flow_ends(glean: &Glean) -> Vec<HashMap<String, String>> {
        test_get_flow_ends(glean)
            .unwrap_or_default()
            .into_iter()
            .map(|e| e.extra.unwrap())
            .collect()
    }

    fn exit_extras(flow: &str, seq: u64, terminating_event: &str) -> HashMap<String, String> {
        [
            ("flow_name", flow.to_string()),
            ("flow_seq", seq.to_string()),
            ("reason", "exit".to_string()),
            ("terminating_event", terminating_event.to_string()),
        ]
        .into_iter()
        .map(|(k, v)| (k.to_string(), v))
        .collect()
    }

    fn record(glean: &Glean, category: &str, name: &str) -> bool {
        event(category, name, true).record_sync(glean, 0, HashMap::new(), 0)
    }

    
    #[test]
    fn worked_example() {
        let (mut glean, _t) = glean_with_flows(vec![onboarding()]);

        glean.session_start();
        let steps = [
            ("onboarding", "started"),
            ("onboarding", "card_shown"),
            ("onboarding", "permission_prompted"),
            ("settings", "opened"),
            ("onboarding", "card_shown"),
            ("onboarding", "dismissed"),
        ];
        
        
        for (category, name) in steps {
            event(category, name, true).record_sync(
                &glean,
                crate::get_timestamp_ms(),
                HashMap::new(),
                0,
            );
        }
        glean.session_end(None);

        let json = glean
            .event_storage()
            .snapshot_as_json(&glean, "events", false)
            .unwrap();
        let rows: Vec<(String, Option<u64>, serde_json::Value)> = json
            .as_array()
            .unwrap()
            .iter()
            .map(|e| {
                (
                    format!(
                        "{}.{}",
                        e["category"].as_str().unwrap(),
                        e["name"].as_str().unwrap()
                    ),
                    e["session"]["event_seq"].as_u64(),
                    e.get("flows").cloned().unwrap_or(serde_json::Value::Null),
                )
            })
            .collect();

        let tagged = serde_json::json!([{"name": "onboarding", "seq": 0}]);
        let none = serde_json::Value::Null;
        let expected = vec![
            ("glean.session_start", None, none.clone()),
            ("onboarding.started", Some(0), tagged.clone()),
            ("onboarding.card_shown", Some(1), tagged.clone()),
            ("onboarding.permission_prompted", Some(2), tagged.clone()),
            ("settings.opened", Some(3), none.clone()),
            ("onboarding.card_shown", Some(4), tagged.clone()),
            ("onboarding.dismissed", Some(5), tagged.clone()),
            ("glean.flow_end", Some(6), none.clone()),
            ("glean.session_end", None, none),
        ];
        let expected: Vec<(String, Option<u64>, serde_json::Value)> = expected
            .into_iter()
            .map(|(name, seq, flows)| (name.to_string(), seq, flows))
            .collect();
        assert_eq!(expected, rows);

        assert_eq!(
            vec![exit_extras("onboarding", 0, "onboarding.dismissed")],
            flow_ends(&glean)
        );
    }

    #[test]
    fn entry_event_while_active_keeps_the_existing_instance() {
        let (mut glean, _t) = glean_with_flows(vec![onboarding()]);
        glean.session_start();

        record(&glean, "onboarding", "started");
        record(&glean, "onboarding", "started");
        record(&glean, "onboarding", "dismissed");

        let starts = event("onboarding", "started", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("onboarding", 0)], starts[0].flows);
        assert_eq!(vec![entry("onboarding", 0)], starts[1].flows);
        assert_eq!(
            vec![exit_extras("onboarding", 0, "onboarding.dismissed")],
            flow_ends(&glean)
        );
    }

    #[test]
    fn exit_event_while_inactive_does_nothing() {
        let (mut glean, _t) = glean_with_flows(vec![onboarding()]);
        glean.session_start();

        record(&glean, "onboarding", "dismissed");

        let dismissed = event("onboarding", "dismissed", true)
            .get_value(&glean, "events")
            .unwrap();
        assert!(dismissed[0].flows.is_empty());
        assert!(flow_ends(&glean).is_empty());
    }

    #[test]
    fn second_attempt_in_a_session_is_a_new_instance() {
        let (mut glean, _t) = glean_with_flows(vec![onboarding()]);
        glean.session_start();

        record(&glean, "onboarding", "started");
        record(&glean, "onboarding", "dismissed");
        record(&glean, "onboarding", "started");
        record(&glean, "onboarding", "card_shown");
        record(&glean, "onboarding", "finished");

        let shown = event("onboarding", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("onboarding", 1)], shown[0].flows);
        assert_eq!(
            vec![
                exit_extras("onboarding", 0, "onboarding.dismissed"),
                exit_extras("onboarding", 1, "onboarding.finished"),
            ],
            flow_ends(&glean)
        );
    }

    #[test]
    fn no_instance_opens_without_an_active_session() {
        let (glean, _t) = glean_with_flows(vec![onboarding()]);

        record(&glean, "onboarding", "started");

        assert!(glean.flow_state.lock().unwrap().active.is_empty());
    }

    #[test]
    fn a_suppressed_entry_event_opens_nothing() {
        let (mut glean, _t) = glean_with_flows(vec![onboarding()]);
        glean.session_start();

        let disabled = EventMetric::new(
            CommonMetricData {
                category: "onboarding".into(),
                name: "started".into(),
                send_in_pings: vec!["events".into()],
                lifetime: Lifetime::Ping,
                in_session: true,
                disabled: true,
                ..Default::default()
            },
            vec![],
        );
        disabled.record_sync(&glean, 0, HashMap::new(), 0);

        assert!(glean.flow_state.lock().unwrap().active.is_empty());
    }

    #[test]
    fn one_event_can_end_one_flow_and_start_another() {
        let (mut glean, _t) = glean_with_flows(vec![
            definition(
                "browse",
                &[
                    ("browse.started", FlowRole::Start),
                    ("checkout.started", FlowRole::End),
                ],
            ),
            definition(
                "checkout",
                &[
                    ("checkout.started", FlowRole::Start),
                    ("checkout.paid", FlowRole::End),
                ],
            ),
        ]);
        glean.session_start();

        record(&glean, "browse", "started");
        record(&glean, "checkout", "started");

        let started = event("checkout", "started", true)
            .get_value(&glean, "events")
            .unwrap();
        
        assert_eq!(
            vec![entry("browse", 0), entry("checkout", 1)],
            started[0].flows
        );
        assert_eq!(
            vec![exit_extras("browse", 0, "checkout.started")],
            flow_ends(&glean)
        );
        let checkout = glean.flow_registry.find("checkout").unwrap();
        assert_eq!(
            Some(1),
            glean
                .flow_state
                .lock()
                .unwrap()
                .active
                .get(&checkout)
                .map(|i| i.seq)
        );
    }

    #[test]
    fn event_ending_two_flows_records_a_flow_end_for_each_in_name_order() {
        let shared_exit = ("app.closed", FlowRole::End);
        let (mut glean, _t) = glean_with_flows(vec![
            definition("zeta", &[("zeta.started", FlowRole::Start), shared_exit]),
            definition("alpha", &[("alpha.started", FlowRole::Start), shared_exit]),
        ]);
        glean.session_start();

        record(&glean, "zeta", "started");
        record(&glean, "alpha", "started");
        record(&glean, "app", "closed");

        assert_eq!(
            vec![
                exit_extras("alpha", 1, "app.closed"),
                exit_extras("zeta", 0, "app.closed"),
            ],
            flow_ends(&glean)
        );
    }

    #[test]
    fn flow_end_carries_a_wall_clock_glean_timestamp() {
        let dir = tempfile::tempdir().unwrap();
        let mut cfg = test_cfg(&dir, vec![onboarding()]);
        cfg.enable_event_timestamps = true;
        let mut glean = Glean::new(cfg, None).unwrap();
        glean.session_start();

        let before = Utc::now().timestamp_millis();
        record(&glean, "onboarding", "started");
        record(&glean, "onboarding", "dismissed");
        let after = Utc::now().timestamp_millis();

        let json = glean
            .event_storage()
            .snapshot_as_json(&glean, "events", false)
            .unwrap();
        let flow_end = json
            .as_array()
            .unwrap()
            .iter()
            .find(|e| e["category"] == "glean" && e["name"] == "flow_end")
            .unwrap();
        let glean_timestamp: i64 = flow_end["extra"]["glean_timestamp"]
            .as_str()
            .unwrap()
            .parse()
            .unwrap();
        assert!((before..=after).contains(&glean_timestamp));
    }

    #[test]
    fn ping_submitted_by_flow_end_is_reported_to_the_caller() {
        let dir = tempfile::tempdir().unwrap();
        let mut cfg = test_cfg(&dir, vec![onboarding()]);
        
        cfg.max_events = Some(4);
        let mut glean = Glean::new(cfg, None).unwrap();
        glean.session_start();

        assert!(!record(&glean, "onboarding", "started"));
        assert!(
            record(&glean, "onboarding", "dismissed"),
            "the ping submitted by flow_end must be reported by the exit event's recording"
        );
    }

    
    
    

    fn two_flows() -> Vec<FlowDefinition> {
        vec![
            definition(
                "alpha",
                &[
                    ("alpha.started", FlowRole::Start),
                    ("alpha.finished", FlowRole::End),
                    ("app.card_shown", FlowRole::Member),
                ],
            ),
            definition(
                "zeta",
                &[
                    ("zeta.started", FlowRole::Start),
                    ("zeta.finished", FlowRole::End),
                ],
            ),
        ]
    }

    fn session_end_extras(flow: &str, seq: u64) -> HashMap<String, String> {
        [
            ("flow_name", flow.to_string()),
            ("flow_seq", seq.to_string()),
            ("reason", "session_end".to_string()),
        ]
        .into_iter()
        .map(|(k, v)| (k.to_string(), v))
        .collect()
    }

    
    
    fn ping_order(glean: &Glean) -> Vec<(String, Option<String>, Option<u64>)> {
        glean
            .event_storage()
            .snapshot_as_json(glean, "events", false)
            .unwrap()
            .as_array()
            .unwrap()
            .iter()
            .map(|e| {
                (
                    format!(
                        "{}.{}",
                        e["category"].as_str().unwrap(),
                        e["name"].as_str().unwrap()
                    ),
                    e["session"]["session_id"].as_str().map(str::to_string),
                    e["session"]["event_seq"].as_u64(),
                )
            })
            .collect()
    }

    fn record_now(glean: &Glean, category: &str, name: &str) {
        event(category, name, true).record_sync(
            glean,
            crate::get_timestamp_ms(),
            HashMap::new(),
            0,
        );
    }

    #[test]
    fn session_end_closes_instances_in_reverse_order_of_opening_before_session_end() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        let session_id = glean.session_manager().session_id().unwrap().to_string();

        
        record_now(&glean, "zeta", "started");
        record_now(&glean, "alpha", "started");
        record_now(&glean, "app", "card_shown");
        glean.session_end(None);

        let id = Some(session_id);
        assert_eq!(
            vec![
                ("glean.session_start".to_string(), None, None),
                ("zeta.started".to_string(), id.clone(), Some(0)),
                ("alpha.started".to_string(), id.clone(), Some(1)),
                ("app.card_shown".to_string(), id.clone(), Some(2)),
                ("glean.flow_end".to_string(), id.clone(), Some(3)),
                ("glean.flow_end".to_string(), id, Some(4)),
                ("glean.session_end".to_string(), None, None),
            ],
            ping_order(&glean)
        );
        assert_eq!(
            vec![
                session_end_extras("alpha", 1),
                session_end_extras("zeta", 0)
            ],
            flow_ends(&glean)
        );
        assert!(glean.flow_state.lock().unwrap().active.is_empty());
    }

    #[test]
    fn replaced_session_closes_instances_in_the_old_session() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        let old_session = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "alpha", "started");

        glean.session_start();

        let flow_end = test_get_flow_ends(&glean).unwrap().pop().unwrap();
        assert_eq!(Some(session_end_extras("alpha", 0)), flow_end.extra);
        assert_eq!(
            old_session,
            flow_end.session.expect("flow_end is in-session").session_id
        );
        assert!(glean.flow_state.lock().unwrap().active.is_empty());
    }

    #[test]
    fn auto_mode_timeout_closes_instances_in_the_timed_out_session() {
        let dir = tempfile::tempdir().unwrap();
        let mut cfg = test_cfg(&dir, two_flows());
        cfg.session_mode = SessionMode::Auto;
        cfg.session_inactivity_timeout_ms = 1;
        let mut glean = Glean::new(cfg, None).unwrap();

        glean.handle_client_active();
        let old_session = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "alpha", "started");
        glean.handle_client_inactive();
        
        std::thread::sleep(std::time::Duration::from_millis(5));

        
        glean.handle_client_active();
        assert_ne!(
            old_session,
            glean.session_manager().session_id().unwrap().to_string()
        );

        let flow_end = test_get_flow_ends(&glean)
            .expect("flow_end should be recorded when the timeout is noticed")
            .pop()
            .unwrap();
        assert_eq!(Some(session_end_extras("alpha", 0)), flow_end.extra);
        assert_eq!(
            old_session,
            flow_end.session.expect("flow_end is in-session").session_id
        );
    }

    #[test]
    fn flow_seq_restarts_at_zero_in_each_session() {
        let (mut glean, _t) = glean_with_flows(two_flows());

        glean.session_start();
        record_now(&glean, "alpha", "started");
        record_now(&glean, "alpha", "finished");
        record_now(&glean, "zeta", "started");
        glean.session_end(None);

        glean.session_start();
        record_now(&glean, "alpha", "started");

        let starts = event("alpha", "started", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("alpha", 0)], starts[0].flows);
        assert_eq!(vec![entry("alpha", 0)], starts[1].flows);
    }

    #[test]
    fn session_end_with_no_active_instances_records_no_flow_end() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        record_now(&glean, "alpha", "started");
        record_now(&glean, "alpha", "finished");
        glean.session_end(None);

        
        assert_eq!(
            vec![exit_extras("alpha", 0, "alpha.finished")],
            flow_ends(&glean)
        );
    }

    
    
    

    const TIMEOUT_MS: u64 = 60_000;

    
    fn timed_flows() -> Vec<FlowDefinition> {
        let mut timed = onboarding();
        timed.auto_close_timeout_ms = Some(TIMEOUT_MS);
        let untimed = definition(
            "untimed",
            &[
                ("untimed.started", FlowRole::Start),
                ("untimed.finished", FlowRole::End),
            ],
        );
        vec![timed, untimed]
    }

    
    fn backdate(glean: &Glean, flow: &str, ms: u64) {
        let id = glean.flow_registry.find(flow).unwrap();
        let mut state = glean.flow_state.lock().unwrap();
        let instance = state.active.get_mut(&id).expect("flow should be active");
        instance.opened_at_ms -= ms as i64;
    }

    fn is_active(glean: &Glean, flow: &str) -> bool {
        let id = glean.flow_registry.find(flow).unwrap();
        glean.flow_state.lock().unwrap().active.contains_key(&id)
    }

    fn timeout_extras(flow: &str, seq: u64) -> HashMap<String, String> {
        [
            ("flow_name", flow.to_string()),
            ("flow_seq", seq.to_string()),
            ("reason", "timeout".to_string()),
        ]
        .into_iter()
        .map(|(k, v)| (k.to_string(), v))
        .collect()
    }

    
    fn queued_events(dir: &tempfile::TempDir) -> Vec<serde_json::Value> {
        let Ok(entries) = std::fs::read_dir(dir.path().join("pending_pings")) else {
            return Vec::new();
        };
        entries
            .filter_map(|entry| std::fs::read_to_string(entry.ok()?.path()).ok())
            .filter_map(|contents| {
                let mut lines = contents.lines();
                let url = lines.next()?;
                if !url.contains("/events/") {
                    return None;
                }
                serde_json::from_str::<serde_json::Value>(lines.next()?).ok()
            })
            .flat_map(|ping| ping["events"].as_array().cloned().unwrap_or_default())
            .collect()
    }

    #[test]
    fn member_event_after_expiry_closes_the_instance_before_it_is_recorded() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS);

        record_now(&glean, "onboarding", "card_shown");

        let shown = event("onboarding", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert!(
            shown[0].flows.is_empty(),
            "noticing event must not be tagged"
        );
        assert_eq!(vec![timeout_extras("onboarding", 0)], flow_ends(&glean));

        
        let order: Vec<(String, Option<u64>)> = ping_order(&glean)
            .into_iter()
            .map(|(name, _, seq)| (name, seq))
            .collect();
        assert_eq!(
            vec![
                ("glean.session_start".to_string(), None),
                ("onboarding.started".to_string(), Some(0)),
                ("glean.flow_end".to_string(), Some(1)),
                ("onboarding.card_shown".to_string(), Some(2)),
            ],
            order
        );
    }

    #[test]
    fn entry_event_after_expiry_opens_a_new_instance_in_the_same_recording() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS);

        record_now(&glean, "onboarding", "started");

        let starts = event("onboarding", "started", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("onboarding", 1)], starts[1].flows);
        assert_eq!(vec![timeout_extras("onboarding", 0)], flow_ends(&glean));
        assert!(is_active(&glean, "onboarding"));
    }

    #[test]
    fn exit_event_after_expiry_records_only_the_timeout() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS);

        record_now(&glean, "onboarding", "finished");

        let finished = event("onboarding", "finished", true)
            .get_value(&glean, "events")
            .unwrap();
        assert!(finished[0].flows.is_empty());
        assert_eq!(vec![timeout_extras("onboarding", 0)], flow_ends(&glean));
    }

    #[test]
    fn instance_within_its_timeout_is_untouched() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS - 1_000);

        record_now(&glean, "onboarding", "card_shown");

        let shown = event("onboarding", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("onboarding", 0)], shown[0].flows);
        assert!(flow_ends(&glean).is_empty());
    }

    #[test]
    fn flow_without_a_timeout_never_times_out() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "untimed", "started");
        backdate(&glean, "untimed", 365 * 24 * 60 * 60 * 1000);

        record_now(&glean, "untimed", "started");

        assert!(flow_ends(&glean).is_empty());
        assert!(is_active(&glean, "untimed"));
    }

    #[test]
    fn an_unrelated_event_does_not_notice_an_expiry() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS);

        record_now(&glean, "settings", "opened");

        assert!(flow_ends(&glean).is_empty());
        assert!(is_active(&glean, "onboarding"));
    }

    #[test]
    fn going_inactive_closes_expired_instances_into_that_events_ping() {
        let dir = tempfile::tempdir().unwrap();
        let mut cfg = test_cfg(&dir, timed_flows());
        cfg.session_mode = SessionMode::Auto;
        cfg.session_inactivity_timeout_ms = 30 * 60 * 1000;
        let mut glean = Glean::new(cfg, None).unwrap();

        glean.handle_client_active();
        record_now(&glean, "onboarding", "started");
        record_now(&glean, "untimed", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS);

        glean.handle_client_inactive();

        assert!(!is_active(&glean, "onboarding"));
        assert!(is_active(&glean, "untimed"));
        let flow_ends: Vec<serde_json::Value> = queued_events(&dir)
            .into_iter()
            .filter(|e| e["category"] == "glean" && e["name"] == "flow_end")
            .collect();
        assert_eq!(1, flow_ends.len());
        assert_eq!("timeout", flow_ends[0]["extra"]["reason"]);
        assert!(
            flow_ends[0]["session"]["event_seq"].is_u64(),
            "flow_end must be recorded in-session"
        );
    }

    #[test]
    fn coming_back_to_a_resumed_session_closes_expired_instances() {
        let dir = tempfile::tempdir().unwrap();
        let mut cfg = test_cfg(&dir, timed_flows());
        cfg.session_mode = SessionMode::Auto;
        cfg.session_inactivity_timeout_ms = 30 * 60 * 1000;
        let mut glean = Glean::new(cfg, None).unwrap();

        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "onboarding", "started");
        glean.handle_client_inactive();
        backdate(&glean, "onboarding", TIMEOUT_MS);

        glean.handle_client_active();

        assert_eq!(
            session_id,
            glean.session_manager().session_id().unwrap().to_string(),
            "session should have resumed"
        );
        let flow_end = test_get_flow_ends(&glean)
            .expect("flow_end should be recorded on resume")
            .pop()
            .unwrap();
        assert_eq!(Some(timeout_extras("onboarding", 0)), flow_end.extra);
        assert_eq!(session_id, flow_end.session.unwrap().session_id);
    }

    #[test]
    fn session_end_records_timeout_for_expired_instances_and_session_end_for_the_rest() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        record_now(&glean, "untimed", "started");
        backdate(&glean, "onboarding", TIMEOUT_MS);

        glean.session_end(None);

        assert_eq!(
            vec![
                timeout_extras("onboarding", 0),
                session_end_extras("untimed", 1)
            ],
            flow_ends(&glean)
        );
    }

    
    
    

    fn auto_cfg(dir: &tempfile::TempDir, flows: Vec<FlowDefinition>) -> InternalConfiguration {
        let mut cfg = test_cfg(dir, flows);
        cfg.session_mode = SessionMode::Auto;
        cfg.session_inactivity_timeout_ms = 30 * 60 * 1000;
        cfg
    }

    
    fn restart(glean: Glean, cfg: InternalConfiguration) -> Glean {
        drop(glean);
        Glean::new(cfg, None).unwrap()
    }

    fn active_seqs(glean: &Glean) -> Vec<(String, u64)> {
        glean
            .flow_state
            .lock()
            .unwrap()
            .active
            .iter()
            .map(|(flow, i)| (glean.flow_registry.flow(*flow).name.clone(), i.seq))
            .collect()
    }

    
    fn backdate_persisted(glean: &Glean, flow: &str, ms: u64) {
        let mut persisted = read_persisted(glean).expect("flow state should be persisted");
        let instance = persisted
            .instances
            .iter_mut()
            .find(|i| i.flow_name == flow)
            .expect("instance should be persisted");
        instance.opened_at_ms -= ms as i64;
        make_flow_state_metric().set_sync(glean, serde_json::to_string(&persisted).unwrap());
    }

    fn abnormal_extras(flow: &str, seq: u64, session_id: &str) -> HashMap<String, String> {
        [
            ("flow_name", flow.to_string()),
            ("flow_seq", seq.to_string()),
            ("reason", "abnormal".to_string()),
            ("session_id", session_id.to_string()),
        ]
        .into_iter()
        .map(|(k, v)| (k.to_string(), v))
        .collect()
    }

    #[test]
    fn opening_and_closing_persist_instances_and_the_counter() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        let session_id = glean.session_manager().session_id().unwrap().to_string();

        record_now(&glean, "alpha", "started");
        record_now(&glean, "zeta", "started");
        record_now(&glean, "zeta", "finished");

        assert_eq!(
            Some(PersistedFlowState {
                session_id: session_id.clone(),
                next_seq: 2,
                instances: vec![PersistedInstance {
                    flow_name: "alpha".into(),
                    flow_seq: 0,
                    session_id,
                    opened_at_ms: read_persisted(&glean).unwrap().instances[0].opened_at_ms,
                }],
            }),
            read_persisted(&glean)
        );

        glean.session_end(None);
        assert!(read_persisted(&glean).is_none(), "cleared at session end");
    }

    #[test]
    fn clean_restart_restores_instances_and_the_counter() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "alpha", "started");
        record_now(&glean, "zeta", "started");
        record_now(&glean, "zeta", "finished");
        glean.handle_client_inactive();

        let mut glean = restart(glean, auto_cfg(&dir, two_flows()));
        assert_eq!(vec![("alpha".to_string(), 0)], active_seqs(&glean));

        glean.handle_client_active();
        assert_eq!(
            session_id,
            glean.session_manager().session_id().unwrap().to_string()
        );
        record_now(&glean, "app", "card_shown");
        record_now(&glean, "zeta", "started");

        let shown = event("app", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("alpha", 0)], shown[0].flows);
        
        assert_eq!(
            vec![("alpha".to_string(), 0), ("zeta".to_string(), 2)],
            active_seqs(&glean)
        );
    }

    #[test]
    fn instance_of_an_unregistered_flow_is_discarded_on_restore_without_a_flow_end() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        record_now(&glean, "alpha", "started");
        record_now(&glean, "zeta", "started");
        glean.handle_client_inactive();

        
        let zeta_only: Vec<FlowDefinition> = two_flows()
            .into_iter()
            .filter(|f| f.name == "zeta")
            .collect();
        let glean = restart(glean, auto_cfg(&dir, zeta_only));

        assert_eq!(vec![("zeta".to_string(), 1)], active_seqs(&glean));
        assert!(flow_ends(&glean).is_empty());
        let persisted = read_persisted(&glean).unwrap();
        assert_eq!(
            vec!["zeta"],
            persisted
                .instances
                .iter()
                .map(|i| i.flow_name.as_str())
                .collect::<Vec<_>>()
        );
    }

    #[test]
    fn instance_of_a_now_disabled_flow_is_restored() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        record_now(&glean, "alpha", "started");
        glean.handle_client_inactive();

        let mut flows = two_flows();
        flows[0].disabled = true;
        let glean = restart(glean, auto_cfg(&dir, flows));

        assert_eq!(vec![("alpha".to_string(), 0)], active_seqs(&glean));
    }

    #[test]
    fn instance_that_expired_while_not_running_is_closed_on_restore() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, timed_flows()), None).unwrap();
        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "onboarding", "started");
        glean.handle_client_inactive();
        backdate_persisted(&glean, "onboarding", TIMEOUT_MS);

        let glean = restart(glean, auto_cfg(&dir, timed_flows()));

        assert!(active_seqs(&glean).is_empty());
        let flow_end = test_get_flow_ends(&glean)
            .expect("flow_end should be recorded at restore")
            .pop()
            .unwrap();
        assert_eq!(Some(timeout_extras("onboarding", 0)), flow_end.extra);
        let session = flow_end.session.expect("recorded in the resumed session");
        assert_eq!(session_id, session.session_id);
        assert!(
            !glean.session_manager().is_active(),
            "session stays inactive"
        );
        assert!(read_persisted(&glean).unwrap().instances.is_empty());
    }

    #[test]
    fn dirty_restart_closes_persisted_instances_as_abnormal_before_session_end() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        
        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "zeta", "started");
        record_now(&glean, "alpha", "started");

        let mut glean = restart(glean, auto_cfg(&dir, two_flows()));
        assert!(active_seqs(&glean).is_empty(), "not restored after a crash");
        glean.recover_session_on_dirty_flag();

        assert_eq!(
            vec![
                abnormal_extras("alpha", 1, &session_id),
                abnormal_extras("zeta", 0, &session_id),
            ],
            flow_ends(&glean)
        );
        let order: Vec<(String, Option<u64>)> = ping_order(&glean)
            .into_iter()
            .filter(|(name, _, _)| name.starts_with("glean."))
            .map(|(name, _, seq)| (name, seq))
            .collect();
        assert_eq!(
            vec![
                ("glean.flow_end".to_string(), None),
                ("glean.flow_end".to_string(), None),
                ("glean.session_end".to_string(), None),
            ],
            order,
            "abnormal flow_ends are out-of-session and precede the recovery session_end"
        );
        assert!(read_persisted(&glean).is_none());
    }

    #[test]
    fn dirty_restart_of_an_inactive_session_closes_instances_as_abnormal() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "alpha", "started");
        glean.handle_client_inactive();
        
        
        glean.set_dirty_flag(true);

        let mut glean = restart(glean, auto_cfg(&dir, two_flows()));
        assert!(active_seqs(&glean).is_empty(), "not restored after a crash");
        glean.recover_session_on_dirty_flag();

        assert_eq!(
            vec![abnormal_extras("alpha", 0, &session_id)],
            flow_ends(&glean)
        );
    }

    #[test]
    fn dirty_restart_skips_instances_of_unregistered_flows() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "alpha", "started");
        record_now(&glean, "zeta", "started");

        let zeta_only: Vec<FlowDefinition> = two_flows()
            .into_iter()
            .filter(|f| f.name == "zeta")
            .collect();
        let mut glean = restart(glean, auto_cfg(&dir, zeta_only));
        glean.recover_session_on_dirty_flag();

        assert_eq!(
            vec![abnormal_extras("zeta", 1, &session_id)],
            flow_ends(&glean)
        );
    }

    #[test]
    fn session_abandoned_on_mode_change_closes_instances_as_abnormal() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        let session_id = glean.session_manager().session_id().unwrap().to_string();
        record_now(&glean, "alpha", "started");
        glean.handle_client_inactive();

        let mut cfg = auto_cfg(&dir, two_flows());
        cfg.session_mode = SessionMode::Lifecycle;
        let glean = restart(glean, cfg);

        assert_eq!(
            vec![abnormal_extras("alpha", 0, &session_id)],
            flow_ends(&glean)
        );
        let order: Vec<String> = ping_order(&glean)
            .into_iter()
            .map(|(name, _, _)| name)
            .collect();
        assert_eq!(vec!["glean.flow_end", "glean.session_end"], order);
        assert!(active_seqs(&glean).is_empty());
        assert!(read_persisted(&glean).is_none());
    }

    #[test]
    fn instances_of_a_session_that_was_not_resumed_are_discarded() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, two_flows()), None).unwrap();
        glean.handle_client_active();
        record_now(&glean, "alpha", "started");
        
        
        glean.set_dirty_flag(false);

        let glean = restart(glean, auto_cfg(&dir, two_flows()));

        assert!(active_seqs(&glean).is_empty());
        assert!(flow_ends(&glean).is_empty());
        assert!(read_persisted(&glean).is_none());
    }

    #[test]
    fn instances_of_a_session_resumed_as_sampled_out_are_discarded() {
        let dir = tempfile::tempdir().unwrap();
        let mut glean = Glean::new(auto_cfg(&dir, timed_flows()), None).unwrap();
        glean.handle_client_active();
        record_now(&glean, "onboarding", "started");
        glean.handle_client_inactive();
        backdate_persisted(&glean, "onboarding", TIMEOUT_MS);

        
        let mut cfg = auto_cfg(&dir, timed_flows());
        cfg.session_sample_rate = 0.0;
        let glean = restart(glean, cfg);

        assert!(active_seqs(&glean).is_empty());
        assert!(flow_ends(&glean).is_empty());
        assert!(read_persisted(&glean).is_none());
    }

    #[test]
    fn entry_event_while_upload_is_disabled_opens_nothing() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.set_upload_enabled(false);
        glean.session_start();

        record_now(&glean, "alpha", "started");
        assert!(active_seqs(&glean).is_empty());
        assert!(read_persisted(&glean).is_none());

        
        
        glean.set_upload_enabled(true);
        record_now(&glean, "alpha", "started");
        assert_eq!(vec![("alpha".to_string(), 0)], active_seqs(&glean));
    }

    #[test]
    fn disabling_upload_resets_flow_state_without_a_flow_end() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        record_now(&glean, "alpha", "started");

        glean.set_upload_enabled(false);

        assert!(active_seqs(&glean).is_empty());
        assert!(read_persisted(&glean).is_none());
        assert!(flow_ends(&glean).is_empty());
    }

    
    
    

    fn set_flows_enabled(glean: &Glean, flows: &[(&str, bool)]) {
        let mut cfg = crate::metrics::RemoteSettingsConfig::new();
        cfg.flows_enabled = flows.iter().map(|(f, e)| (f.to_string(), *e)).collect();
        glean.apply_server_knobs_config(cfg);
    }

    #[test]
    fn flow_shipped_disabled_does_not_open() {
        let mut flows = two_flows();
        flows[0].disabled = true;
        let (mut glean, _t) = glean_with_flows(flows);
        glean.session_start();

        record_now(&glean, "alpha", "started");

        let started = event("alpha", "started", true)
            .get_value(&glean, "events")
            .unwrap();
        assert!(started[0].flows.is_empty());
        assert!(active_seqs(&glean).is_empty());
    }

    #[test]
    fn server_knobs_can_enable_a_flow_shipped_disabled() {
        let mut flows = two_flows();
        flows[0].disabled = true;
        let (mut glean, _t) = glean_with_flows(flows);
        glean.session_start();

        set_flows_enabled(&glean, &[("alpha", true)]);
        record_now(&glean, "alpha", "started");

        assert_eq!(vec![("alpha".to_string(), 0)], active_seqs(&glean));
    }

    #[test]
    fn server_knobs_can_disable_a_flow() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();

        set_flows_enabled(&glean, &[("alpha", false)]);
        record_now(&glean, "alpha", "started");
        record_now(&glean, "zeta", "started");

        
        assert_eq!(vec![("zeta".to_string(), 0)], active_seqs(&glean));
        let started = event("alpha", "started", true)
            .get_value(&glean, "events")
            .unwrap();
        assert!(started[0].flows.is_empty());
    }

    #[test]
    fn toggling_the_override_never_affects_an_open_instance() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        record_now(&glean, "alpha", "started");

        set_flows_enabled(&glean, &[("alpha", false)]);
        record_now(&glean, "app", "card_shown");
        set_flows_enabled(&glean, &[("alpha", true)]);
        record_now(&glean, "alpha", "finished");

        let shown = event("app", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("alpha", 0)], shown[0].flows);
        assert_eq!(
            vec![exit_extras("alpha", 0, "alpha.finished")],
            flow_ends(&glean)
        );
    }

    #[test]
    fn disabled_instance_ends_naturally_and_the_next_one_does_not_open() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        record_now(&glean, "alpha", "started");
        set_flows_enabled(&glean, &[("alpha", false)]);

        record_now(&glean, "alpha", "finished");
        record_now(&glean, "alpha", "started");

        assert_eq!(
            vec![exit_extras("alpha", 0, "alpha.finished")],
            flow_ends(&glean)
        );
        assert!(active_seqs(&glean).is_empty());
    }

    #[test]
    fn flow_shipped_disabled_leaves_no_trace_over_a_whole_session() {
        let mut flows = two_flows();
        flows[0].disabled = true;
        let (mut glean, _t) = glean_with_flows(flows);
        glean.session_start();

        record_now(&glean, "alpha", "started");
        record_now(&glean, "app", "card_shown");
        record_now(&glean, "alpha", "finished");
        glean.session_end(None);

        
        for (category, name) in [
            ("alpha", "started"),
            ("app", "card_shown"),
            ("alpha", "finished"),
        ] {
            let events = event(category, name, true)
                .get_value(&glean, "events")
                .unwrap();
            assert!(events[0].flows.is_empty(), "{category}.{name} was tagged");
        }
        assert!(flow_ends(&glean).is_empty());
        assert_eq!(None, not_started(&glean, "alpha"));
    }

    #[test]
    fn enabling_a_flow_mid_flow_does_not_adopt_events_already_recorded() {
        let mut flows = two_flows();
        flows[0].disabled = true;
        let (mut glean, _t) = glean_with_flows(flows);
        glean.session_start();

        
        
        record_now(&glean, "alpha", "started");
        record_now(&glean, "app", "card_shown");
        set_flows_enabled(&glean, &[("alpha", true)]);
        record_now(&glean, "app", "card_shown");
        record_now(&glean, "alpha", "finished");

        
        
        let shown = event("app", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert!(shown.iter().all(|e| e.flows.is_empty()));
        assert!(active_seqs(&glean).is_empty());
        assert!(flow_ends(&glean).is_empty());
        assert_eq!(None, not_started(&glean, "alpha"));

        
        record_now(&glean, "alpha", "started");
        record_now(&glean, "alpha", "finished");
        assert_eq!(
            vec![exit_extras("alpha", 0, "alpha.finished")],
            flow_ends(&glean)
        );
    }

    #[test]
    fn disabled_mid_flow_instance_still_ends_at_session_end() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();
        record_now(&glean, "alpha", "started");
        set_flows_enabled(&glean, &[("alpha", false)]);
        record_now(&glean, "app", "card_shown");

        glean.session_end(None);

        
        let shown = event("app", "card_shown", true)
            .get_value(&glean, "events")
            .unwrap();
        assert_eq!(vec![entry("alpha", 0)], shown[0].flows);
        assert_eq!(vec![session_end_extras("alpha", 0)], flow_ends(&glean));
    }

    #[test]
    fn disabled_mid_flow_instance_still_times_out() {
        let (mut glean, _t) = glean_with_flows(timed_flows());
        glean.session_start();
        record_now(&glean, "onboarding", "started");
        set_flows_enabled(&glean, &[("onboarding", false)]);
        backdate(&glean, "onboarding", TIMEOUT_MS);

        record_now(&glean, "onboarding", "card_shown");
        record_now(&glean, "onboarding", "started");

        
        assert_eq!(vec![timeout_extras("onboarding", 0)], flow_ends(&glean));
        assert!(!is_active(&glean, "onboarding"));
    }

    #[test]
    fn unknown_flow_in_the_override_is_ignored() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();

        set_flows_enabled(&glean, &[("no_such_flow", false)]);
        record_now(&glean, "alpha", "started");

        assert_eq!(vec![("alpha".to_string(), 0)], active_seqs(&glean));
    }

    #[test]
    fn flows_enabled_is_parsed_from_the_server_knobs_payload() {
        let cfg = crate::metrics::RemoteSettingsConfig::try_from(
            r#"{"flows_enabled": {"alpha": false, "zeta": true}}"#.to_string(),
        )
        .unwrap();
        assert_eq!(Some(&false), cfg.flows_enabled.get("alpha"));
        assert_eq!(Some(&true), cfg.flows_enabled.get("zeta"));
    }

    #[test]
    fn disabling_a_boundary_event_is_reported() {
        let registry = FlowRegistry::new(&two_flows());
        let metrics_enabled: HashMap<String, bool> = [
            
            ("alpha.started", false),
            
            ("zeta.finished", false),
            
            ("app.card_shown", false),
            
            ("zeta.started", true),
            
            ("settings.opened", false),
        ]
        .into_iter()
        .map(|(k, v)| (k.to_string(), v))
        .collect();

        assert_eq!(
            vec![
                ("alpha.started", vec!["alpha"]),
                ("zeta.finished", vec!["zeta"])
            ],
            boundary_events_disabled(&registry, &metrics_enabled)
        );
    }

    
    
    

    fn not_started(glean: &Glean, flow: &str) -> Option<u32> {
        glean
            .additional_metrics
            .flows_not_started
            .get(flow)
            .get_value(glean, "metrics")
    }

    #[test]
    fn entry_event_without_a_session_counts_its_flow_as_not_started() {
        let (glean, _t) = glean_with_flows(two_flows());

        record_now(&glean, "alpha", "started");
        record_now(&glean, "alpha", "started");

        assert_eq!(Some(2), not_started(&glean, "alpha"));
        assert_eq!(None, not_started(&glean, "zeta"));
        assert!(active_seqs(&glean).is_empty());
    }

    #[test]
    fn entry_event_in_a_session_is_not_counted() {
        let (mut glean, _t) = glean_with_flows(two_flows());
        glean.session_start();

        record_now(&glean, "alpha", "started");
        
        record_now(&glean, "alpha", "started");

        assert_eq!(None, not_started(&glean, "alpha"));
    }

    #[test]
    fn non_entry_events_without_a_session_are_not_counted() {
        let (glean, _t) = glean_with_flows(two_flows());

        record_now(&glean, "app", "card_shown");
        record_now(&glean, "alpha", "finished");

        assert_eq!(None, not_started(&glean, "alpha"));
    }

    #[test]
    fn disabled_flow_is_not_counted_as_not_started() {
        let mut flows = two_flows();
        flows[0].disabled = true;
        let (glean, _t) = glean_with_flows(flows);
        set_flows_enabled(&glean, &[("zeta", false)]);

        record_now(&glean, "alpha", "started");
        record_now(&glean, "zeta", "started");

        assert_eq!(None, not_started(&glean, "alpha"));
        assert_eq!(None, not_started(&glean, "zeta"));
    }

    #[test]
    fn labels_are_the_registered_flow_names_beyond_the_dynamic_label_cap() {
        
        
        let flows: Vec<FlowDefinition> = (0..20)
            .map(|i| {
                definition(
                    &format!("flow_{i:02}"),
                    &[(&format!("flow_{i:02}.started"), FlowRole::Start)],
                )
            })
            .collect();
        let (glean, _t) = glean_with_flows(flows);

        for i in 0..20 {
            record_now(&glean, &format!("flow_{i:02}"), "started");
        }

        for i in 0..20 {
            assert_eq!(Some(1), not_started(&glean, &format!("flow_{i:02}")));
        }
        assert_eq!(None, not_started(&glean, "__other__"));
    }
}
