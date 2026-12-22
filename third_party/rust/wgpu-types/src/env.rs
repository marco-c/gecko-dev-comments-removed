use alloc::string::String;



pub fn var(_key: &str) -> Option<String> {
    #[cfg(feature = "std")]
    return std::env::var(_key).ok();

    #[cfg(not(feature = "std"))]
    return None;
}

pub(crate) fn is_set(_key: &str) -> bool {
    #[cfg(feature = "std")]
    return std::env::var_os(_key).is_some();

    #[cfg(not(feature = "std"))]
    return false;
}
