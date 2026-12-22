







#ifndef SkJpegUtility_DEFINED
#define SkJpegUtility_DEFINED

#include "include/core/SkTypes.h"
#include "src/partition_alloc/raw_ptr.h"

#include <cstdint>

extern "C" {
    
    
    #include <stdio.h> 
    #include "jpeglib.h"  
}

class SkWStream;

void skjpeg_error_exit(j_common_ptr cinfo);





struct SK_SPI skjpeg_destination_mgr : jpeg_destination_mgr {
    skjpeg_destination_mgr(SkWStream* stream);

    const raw_ptr<SkWStream> fStream;

    enum {
        kBufferSize = 1024
    };
    uint8_t fBuffer[kBufferSize];
};

#endif
