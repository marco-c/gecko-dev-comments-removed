





#ifndef mozilla_SharedLibrary_h
#define mozilla_SharedLibrary_h

#ifdef MOZILLA_INTERNAL_API

#  include "mozilla/Char16.h"
#  include "prlink.h"

namespace mozilla {







inline PRLibrary*
#  ifdef _WIN32
LoadLibraryWithFlags(char16ptr_t aPath, PRUint32 aFlags = 0)
#  else
LoadLibraryWithFlags(const char* aPath, PRUint32 aFlags = 0)
#  endif
{
  PRLibSpec libSpec;
#  ifdef _WIN32
  libSpec.type = PR_LibSpec_PathnameU;
  libSpec.value.pathname_u = aPath;
#  else
  libSpec.type = PR_LibSpec_Pathname;
  libSpec.value.pathname = aPath;
#  endif
  return PR_LoadLibraryWithFlags(libSpec, aFlags);
}

} 

#endif 

#endif 
