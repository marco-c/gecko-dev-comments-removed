









bool __attribute__((visibility("default"))) gBreakpadInjectorEnabled = false;

bool TestEnabled(void* ) { return gBreakpadInjectorEnabled; }

bool SetGlobalExceptionHandler(...) { return false; }

void __attribute__((constructor)) SetBreakpadExceptionHandler() {}
