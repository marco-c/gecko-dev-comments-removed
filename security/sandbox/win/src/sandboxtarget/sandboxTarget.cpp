



#include "sandboxTarget.h"

#include "mozilla/CpuInfo.h"
#include "mozilla/DynamicallyLinkedFunctionPtr.h"
#include "mozilla/SandboxSettings.h"
#include "mozilla/WindowsStackWalkInitialization.h"
#include "sandbox/win/src/sandbox.h"

namespace mozilla {




SandboxTarget* SandboxTarget::Instance() {
  static SandboxTarget sb;
  return &sb;
}

void SandboxTarget::StartSandbox() {
  if (mTargetServices) {
#if defined(_M_AMD64) || defined(_M_ARM64)
    
    
    InstallStackWalkSuppressionHooks();
#endif  

    mTargetServices->LowerToken();
    NotifyStartObservers();
  }
}

#if defined(_M_X64)
static bool IsX64EmulatedOnArm64() {
  static const StaticDynamicallyLinkedFunctionPtr<decltype(&::IsWow64Process2)>
      isWow64Process2(L"kernel32.dll", "IsWow64Process2");
  if (!isWow64Process2) {
    return false;
  }

  USHORT processMachine;
  USHORT nativeMachine;
  return isWow64Process2(::GetCurrentProcess(), &processMachine,
                         &nativeMachine) &&
         nativeMachine == IMAGE_FILE_MACHINE_ARM64;
}
#endif  

void SandboxTarget::LowerContentSandbox() {
  if (GetEffectiveContentSandboxLevel() > 7) {
    
    ::LoadLibraryW(L"freebl3.dll");
    ::LoadLibraryW(L"softokn3.dll");
#if defined(_M_X64)
    
    
    if (IsX64EmulatedOnArm64()) {
      ::LoadLibraryExW(L"TextShaping.dll", nullptr,
                       LOAD_LIBRARY_SEARCH_SYSTEM32);
      ::LoadLibraryExW(L"avrt.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
#endif  
    
    (void)GetCpuFrequencyMHz();
  }

  StartSandbox();
}

void SandboxTarget::NotifyStartObservers() {
  for (auto&& obs : mStartObservers) {
    if (!obs) {
      continue;
    }

    obs();
  }

  mStartObservers.clear();
}

}  
