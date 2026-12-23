



#ifndef TOOLKIT_CRASHREPORTER_DIRECTAUXVDUMPINFO_H_
#define TOOLKIT_CRASHREPORTER_DIRECTAUXVDUMPINFO_H_

#include <stddef.h>



struct DirectAuxvDumpInfo {
  size_t program_header_count;
  size_t program_header_address;
  size_t linux_gate_address;
  size_t entry_address;
};

#endif  
