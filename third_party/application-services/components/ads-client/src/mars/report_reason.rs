




#[derive(Clone, Debug, PartialEq)]
pub enum ReportReason {
    Inappropriate,
    Misleading,
    NotInterested,
    Offensive,
    Scam,
    SeenTooManyTimes,
    Other(String),
}

impl ReportReason {
    pub(crate) fn as_str(&self) -> &'static str {
        match self {
            ReportReason::Inappropriate => "inappropriate",
            ReportReason::Misleading => "misleading",
            ReportReason::NotInterested => "not_interested",
            ReportReason::Offensive => "offensive",
            ReportReason::Scam => "scam",
            ReportReason::SeenTooManyTimes => "seen_too_many_times",
            ReportReason::Other(_) => "other",
        }
    }

    pub(crate) fn into_user_comment(self) -> Option<String> {
        match self {
            ReportReason::Inappropriate
            | ReportReason::Misleading
            | ReportReason::NotInterested
            | ReportReason::Offensive
            | ReportReason::Scam
            | ReportReason::SeenTooManyTimes => None,
            ReportReason::Other(msg) => Some(msg),
        }
    }
}
