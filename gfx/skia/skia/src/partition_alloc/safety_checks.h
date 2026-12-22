






#ifndef SRC_PARTITION_ALLOC_SAFETY_CHECKS_H_
#define SRC_PARTITION_ALLOC_SAFETY_CHECKS_H_

#if defined(SK_USE_PARTITION_ALLOC_AS_MALLOC)
#include "partition_alloc/safety_checks.h"
#define SK_SCOPED_DISABLE_PARTITION_ALLOC_SAFETY_CHECKS \
  partition_alloc::ScopedSafetyChecksExclusion _miracleObjExclusion
#endif

#endif  
