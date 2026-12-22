






#ifndef SRC_PARTITION_ALLOC_RAW_PTR_EXCLUSION_H_
#define SRC_PARTITION_ALLOC_RAW_PTR_EXCLUSION_H_

#if defined(SK_USE_PARTITION_ALLOC)
#include "partition_alloc/pointers/raw_ptr_exclusion.h"
#else
#include "src/partition_alloc/noop/raw_ptr_exclusion.h"
#endif

#endif  
