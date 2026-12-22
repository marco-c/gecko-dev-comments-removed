









#ifndef INCLUDE_LIBYUV_ROTATE_ARGB_H_
#define INCLUDE_LIBYUV_ROTATE_ARGB_H_

#include <stdint.h>

#include "libyuv/basic_types.h"
#include "libyuv/rotate.h"  

#ifdef __cplusplus
namespace libyuv {
extern "C" {
#endif


LIBYUV_API
int ARGBRotate(const uint8_t* src_argb,
               int src_stride_argb,
               uint8_t* dst_argb,
               int dst_stride_argb,
               int src_width,
               int src_height,
               enum RotationMode mode);



#define AR30Rotate ARGBRotate
#define AB30Rotate ARGBRotate


LIBYUV_API
int RGBRotate(const uint8_t* src_rgb,
              int src_stride_rgb,
              uint8_t* dst_rgb,
              int dst_stride_rgb,
              int src_width,
              int src_height,
              enum RotationMode mode);

#ifdef __cplusplus
}  
}  
#endif

#endif  
