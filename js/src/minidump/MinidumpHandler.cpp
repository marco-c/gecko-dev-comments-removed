



#include "minidump/MinidumpHandler.h"

#include <stdlib.h>

#include "jsapi.h"

#include "linux/handler/exception_handler.h"

using google_breakpad::ExceptionHandler;
using google_breakpad::MinidumpDescriptor;

static ExceptionHandler* gExceptionHandler = nullptr;

static bool Filter(void* ) {
  return !js::WasIntentionalCrashNoted();
}

void js::minidump::InstallFromEnvironment() {
  const char* dir = getenv("JS_MINIDUMP_DIR");
  if (!dir || !*dir || gExceptionHandler) {
    return;
  }

  MinidumpDescriptor descriptor(dir);
  gExceptionHandler = new ExceptionHandler(descriptor, Filter, nullptr, nullptr,
                                            true,
                                            -1);
}
