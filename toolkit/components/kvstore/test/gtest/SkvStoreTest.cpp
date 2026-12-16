


#include "gtest/gtest.h"

extern "C" {

void Rust_SkvStoreTestUnderMaintenance();
void Rust_SkvStoreTestClosingDuringMaintenance();
void Rust_SkvStoreTestMaintenanceSucceeds();
void Rust_SkvStoreTestMaintenanceFails();
void Rust_SkvStoreTestRenamesCorruptDatabaseFile();

}  

TEST(SkvStoreTest, UnderMaintenance)
{
  Rust_SkvStoreTestUnderMaintenance();
}

TEST(SkvStoreTest, ClosingDuringMaintenance)
{
  Rust_SkvStoreTestClosingDuringMaintenance();
}

TEST(SkvStoreTest, MaintenanceSucceeds)
{
  Rust_SkvStoreTestMaintenanceSucceeds();
}

TEST(SkvStoreTest, MaintenanceFails)
{
  Rust_SkvStoreTestMaintenanceFails();
}

TEST(SkvStoreTest, RenamesCorruptDatabaseFile)
{
  Rust_SkvStoreTestRenamesCorruptDatabaseFile();
}

extern "C" void Rust_SkvDatabaseHandleDrop();

TEST(SkvStoreTest, DatabaseHandleDrop)
{
  Rust_SkvDatabaseHandleDrop();
}

extern "C" void Rust_SkvIdleWaitReleasesWaker();
TEST(SkvStoreTest, IdleWaitReleasesWaker)
{
  Rust_SkvIdleWaitReleasesWaker();
}

extern "C" void Rust_SkvShutdownWithPendingRead();

TEST(SkvStoreTest, ShutdownWithPendingRead)
{
  Rust_SkvShutdownWithPendingRead();
}

extern "C" void Rust_SkvRejectedDispatch();

TEST(SkvStoreTest, RejectedDispatch)
{
  Rust_SkvRejectedDispatch();
}
