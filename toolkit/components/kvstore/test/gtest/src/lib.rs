


mod latch;
mod queue;
mod store;

#[no_mangle]
pub extern "C" fn Rust_SkvStoreTestUnderMaintenance() {
    store::under_maintenance();
}

#[no_mangle]
pub extern "C" fn Rust_SkvStoreTestClosingDuringMaintenance() {
    store::close_during_maintenance();
}

#[no_mangle]
pub extern "C" fn Rust_SkvStoreTestMaintenanceSucceeds() {
    store::maintenance_succeeds();
}

#[no_mangle]
pub extern "C" fn Rust_SkvStoreTestMaintenanceFails() {
    store::maintenance_fails();
}

#[no_mangle]
pub extern "C" fn Rust_SkvStoreTestRenamesCorruptDatabaseFile() {
    store::renames_corrupt_database_file();
}


fn spin_until(reason: &'static str, test: impl std::future::Future<Output = ()> + 'static) {
    
    unsafe { moz_task::gtest_only::spin_event_loop_until(reason, test) }.unwrap();
}

#[no_mangle]
pub extern "C" fn Rust_SkvDatabaseHandleDrop() {
    spin_until(
        "skv:test:drop",
        kvstore::skv::interface::gtest_only::database_handle_drop(),
    );
}

#[no_mangle]
pub extern "C" fn Rust_SkvIdleWaitReleasesWaker() {
    queue::idle_wait_releases_waker();
}

#[no_mangle]
pub extern "C" fn Rust_SkvShutdownWithPendingRead() {
    spin_until(
        "skv:test:shutdown_with_pending_read",
        kvstore::skv::interface::gtest_only::shutdown_with_pending_read(),
    );
}

#[no_mangle]
pub extern "C" fn Rust_SkvRejectedDispatch() {
    spin_until(
        "skv:test:rejected_dispatch",
        kvstore::skv::interface::gtest_only::rejected_dispatch(),
    );
}
