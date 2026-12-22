















pub fn is_macos_aarch64() -> bool {
    is_macos() && std::env::consts::ARCH == "aarch64"
}

pub fn is_macos() -> bool {
    std::env::consts::OS == "macos"
}
