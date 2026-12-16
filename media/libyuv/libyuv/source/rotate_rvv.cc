









#include "libyuv/rotate_row.h"
#include "libyuv/row.h"


#if !defined(LIBYUV_DISABLE_RVV) && defined(__riscv_vector)
#ifdef __cplusplus
namespace libyuv {
extern "C" {
#endif

#ifndef RVV_VL_CLOBBER
#ifdef __clang__
#define RVV_VL_CLOBBER
#else
#define RVV_VL_CLOBBER "vl",
#endif
#endif

#if defined(HAS_TRANSPOSEWXH_RVV) || defined(HAS_TRANSPOSEUVWXH_RVV)





static void TransposeWxH_Byte_RVV(const uint8_t* src,
                                  int src_stride,
                                  uint8_t* dst_a,
                                  ptrdiff_t dst_stride_a,
                                  uint8_t* dst_b,
                                  ptrdiff_t dst_stride_b,
                                  int byte_width,
                                  int height) {
  int tile_w;
  int tile_h;
  asm volatile(
      "vsetvli %[tw], %[cw], e8, m1, ta, ma  \n"
      "vsetvli %[th], %[ch], e32, m4, ta, ma \n"
      : [tw] "=&r"(tile_w), [th] "=r"(tile_h)
      : [cw] "r"(64), [ch] "r"(128)
      : RVV_VL_CLOBBER "vtype");
  const ptrdiff_t s_stride = src_stride;
  
  const ptrdiff_t t_stride = (ptrdiff_t)tile_w + 4;
  uint32_t tile[128 * 17] __attribute__((aligned(64)));

  if (byte_width <= 0 || height <= 0) {
    return;
  }

  for (int y = 0; y < height; y += tile_h) {
    const int bh = (height - y) < tile_h ? (height - y) : tile_h;
    const uint8_t* s_strip = src + (ptrdiff_t)y * s_stride;
    uint8_t* da_strip = dst_a + (ptrdiff_t)y;
    uint8_t* db_strip = dst_b + (ptrdiff_t)y;
    for (int x = 0; x < byte_width; x += tile_w) {
      const int bw = (byte_width - x) < tile_w ? (byte_width - x) : tile_w;
      const uint8_t* sp = s_strip + (ptrdiff_t)x;
      uint8_t* da = da_strip + (ptrdiff_t)(x >> 1) * dst_stride_a;
      uint8_t* db = db_strip + (ptrdiff_t)(x >> 1) * dst_stride_b;
      uint8_t* tp;
      int cnt;
      asm volatile(
          
          "vsetvli  zero, %[bw], e8, m1, ta, ma         \n"
          "mv       %[tp], %[tbase]                     \n"
          "mv       %[cnt], %[bh]                       \n"
          "addi     %[cnt], %[cnt], -4                  \n"
          "bltz     %[cnt], 2f                          \n"
          "1:                                           \n"
          "vle8.v   v0, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vle8.v   v1, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vle8.v   v2, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vle8.v   v3, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vse8.v   v0, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "vse8.v   v1, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "vse8.v   v2, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "vse8.v   v3, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "addi     %[cnt], %[cnt], -4                  \n"
          "bgez     %[cnt], 1b                          \n"
          "2:                                           \n"
          "addi     %[cnt], %[cnt], 4                   \n"
          "beqz     %[cnt], 3f                          \n"
          "22:                                          \n"
          "vle8.v   v0, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vse8.v   v0, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "addi     %[cnt], %[cnt], -1                  \n"
          "bnez     %[cnt], 22b                         \n"

          
          
          "3:                                           \n"
          "mv       %[tp], %[tbase]                     \n"
          "mv       %[cnt], %[bw]                       \n"
          "addi     %[cnt], %[cnt], -8                  \n"
          "bltz     %[cnt], 40f                         \n"
          "31:                                          \n"
          "vsetvli  zero, %[bh], e32, m4, ta, ma        \n"
          "vlse32.v v0, (%[tp]), %[ts]                  \n"
          "addi     %[tp], %[tp], 4                     \n"
          "vlse32.v v16, (%[tp]), %[ts]                 \n"
          "addi     %[tp], %[tp], 4                     \n"
          "vsetvli  zero, %[bh], e16, m2, ta, ma        \n"
          "vnsrl.wi v4, v0, 0                           \n"
          "vnsrl.wi v6, v0, 16                          \n"
          "vnsrl.wi v20, v16, 0                         \n"
          "vnsrl.wi v22, v16, 16                        \n"
          "vsetvli  zero, %[bh], e8, m1, ta, ma         \n"
          "vnsrl.wi v8, v4, 0                           \n"
          "vnsrl.wi v9, v4, 8                           \n"
          "vnsrl.wi v10, v6, 0                          \n"
          "vnsrl.wi v11, v6, 8                          \n"
          "vnsrl.wi v24, v20, 0                         \n"
          "vnsrl.wi v25, v20, 8                         \n"
          "vnsrl.wi v26, v22, 0                         \n"
          "vnsrl.wi v27, v22, 8                         \n"
          "vse8.v   v8, (%[da])                         \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vse8.v   v9, (%[db])                         \n"
          "add      %[db], %[db], %[dsb]                \n"
          "vse8.v   v10, (%[da])                        \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vse8.v   v11, (%[db])                        \n"
          "add      %[db], %[db], %[dsb]                \n"
          "vse8.v   v24, (%[da])                        \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vse8.v   v25, (%[db])                        \n"
          "add      %[db], %[db], %[dsb]                \n"
          "vse8.v   v26, (%[da])                        \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vse8.v   v27, (%[db])                        \n"
          "add      %[db], %[db], %[dsb]                \n"
          "addi     %[cnt], %[cnt], -8                  \n"
          "bgez     %[cnt], 31b                         \n"

          
          "40:                                          \n"
          "addi     %[cnt], %[cnt], 4                   \n"
          "bltz     %[cnt], 5f                          \n"
          "vsetvli  zero, %[bh], e32, m4, ta, ma        \n"
          "vlse32.v v0, (%[tp]), %[ts]                  \n"
          "addi     %[tp], %[tp], 4                     \n"
          "vsetvli  zero, %[bh], e16, m2, ta, ma        \n"
          "vnsrl.wi v4, v0, 0                           \n"
          "vnsrl.wi v6, v0, 16                          \n"
          "vsetvli  zero, %[bh], e8, m1, ta, ma         \n"
          "vnsrl.wi v8, v4, 0                           \n"
          "vnsrl.wi v9, v4, 8                           \n"
          "vnsrl.wi v10, v6, 0                          \n"
          "vnsrl.wi v11, v6, 8                          \n"
          "vse8.v   v8, (%[da])                         \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vse8.v   v9, (%[db])                         \n"
          "add      %[db], %[db], %[dsb]                \n"
          "vse8.v   v10, (%[da])                        \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vse8.v   v11, (%[db])                        \n"
          "add      %[db], %[db], %[dsb]                \n"
          "addi     %[cnt], %[cnt], -4                  \n"

          
          "5:                                           \n"
          "addi     %[cnt], %[cnt], 4                   \n"
          "beqz     %[cnt], 6f                          \n"
          "vsetvli  zero, %[bh], e32, m4, ta, ma        \n"
          "vlse32.v v0, (%[tp]), %[ts]                  \n"
          "vsetvli  zero, %[bh], e16, m2, ta, ma        \n"
          "vnsrl.wi v4, v0, 0                           \n"
          "vnsrl.wi v6, v0, 16                          \n"
          "vsetvli  zero, %[bh], e8, m1, ta, ma         \n"
          "vnsrl.wi v8, v4, 0                           \n"
          "vse8.v   v8, (%[da])                         \n"
          "addi     %[cnt], %[cnt], -1                  \n"
          "beqz     %[cnt], 6f                          \n"
          "add      %[da], %[da], %[dsa]                \n"
          "vnsrl.wi v9, v4, 8                           \n"
          "vse8.v   v9, (%[db])                         \n"
          "addi     %[cnt], %[cnt], -1                  \n"
          "beqz     %[cnt], 6f                          \n"
          "vnsrl.wi v10, v6, 0                          \n"
          "vse8.v   v10, (%[da])                        \n"
          "6:                                           \n"
          : [sp] "+r"(sp),            
            [da] "+r"(da),            
            [db] "+r"(db),            
            [tp] "=&r"(tp),           
            [cnt] "=&r"(cnt)          
          : [tbase] "r"(tile),        
            [bw] "r"(bw),             
            [bh] "r"(bh),             
            [ss] "r"(s_stride),       
            [ts] "r"(t_stride),       
            [dsa] "r"(dst_stride_a),  
            [dsb] "r"(dst_stride_b)   
          : RVV_VL_CLOBBER "vtype", "memory", "v0", "v1", "v2", "v3", "v4",
            "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v16", "v17", "v18",
            "v19", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "v27");
    }
  }
}
#endif  

#ifdef HAS_TRANSPOSEWXH_RVV
void TransposeWxH_RVV(const uint8_t* src,
                      int src_stride,
                      uint8_t* dst,
                      int dst_stride,
                      int width,
                      int height) {
  const ptrdiff_t d = dst_stride;
  TransposeWxH_Byte_RVV(src, src_stride, dst, d * 2, dst + (width > 1 ? d : 0),
                        d * 2, width, height);
}
#endif  

#ifdef HAS_TRANSPOSEUVWXH_RVV
void TransposeUVWxH_RVV(const uint8_t* src,
                        int src_stride,
                        uint8_t* dst_a,
                        int dst_stride_a,
                        uint8_t* dst_b,
                        int dst_stride_b,
                        int width,
                        int height) {
  TransposeWxH_Byte_RVV(src, src_stride, dst_a, dst_stride_a, dst_b,
                        dst_stride_b, width * 2, height);
}
#endif  

#ifdef HAS_TRANSPOSEWX4_32_RVV



void TransposeWx4_32_RVV(const uint8_t* src,
                         int src_stride,
                         uint8_t* dst,
                         int dst_stride,
                         int width) {
  int vl;
  ptrdiff_t src_step;
  ptrdiff_t dst_step;
  uint8_t* dst1 = dst + (ptrdiff_t)dst_stride;
  uint8_t* dst2 = dst1 + (ptrdiff_t)dst_stride;
  uint8_t* dst3 = dst2 + (ptrdiff_t)dst_stride;
  asm volatile(
      "vsetvli      %[vl], %[w], e32, m2, ta, ma       \n"
      "slli         %[dst_step], %[vl], 2              \n"
      "mul          %[src_step], %[vl], %[src_stride]  \n"
      "sub          %[w], %[w], %[vl]                  \n"
      "bltz         %[w], 2f                           \n"
      "1:                                              \n"
      "vsetvli      zero, %[vl], e32, m2, ta, ma       \n"
      "vlsseg4e32.v v8, (%[src]), %[src_stride]        \n"
      "add          %[src], %[src], %[src_step]        \n"
      "vsetvli      zero, %[dst_step], e8, m2, ta, ma  \n"
      "vse8.v       v8, (%[dst0])                      \n"
      "vse8.v       v10, (%[dst1])                     \n"
      "vse8.v       v12, (%[dst2])                     \n"
      "vse8.v       v14, (%[dst3])                     \n"
      "add          %[dst0], %[dst0], %[dst_step]      \n"
      "add          %[dst1], %[dst1], %[dst_step]      \n"
      "add          %[dst2], %[dst2], %[dst_step]      \n"
      "add          %[dst3], %[dst3], %[dst_step]      \n"
      "sub          %[w], %[w], %[vl]                  \n"
      "bgez         %[w], 1b                           \n"
      "2:                                              \n"
      "add          %[w], %[w], %[vl]                  \n"
      "beqz         %[w], 3f                           \n"
      "vsetvli      %[vl], %[w], e32, m2, ta, ma       \n"
      "vlsseg4e32.v v8, (%[src]), %[src_stride]        \n"
      "slli         %[dst_step], %[vl], 2              \n"
      "vsetvli      zero, %[dst_step], e8, m2, ta, ma  \n"
      "vse8.v       v8, (%[dst0])                      \n"
      "vse8.v       v10, (%[dst1])                     \n"
      "vse8.v       v12, (%[dst2])                     \n"
      "vse8.v       v14, (%[dst3])                     \n"
      "3:                                              \n"
      : [w] "+r"(width),                         
        [src] "+r"(src),                         
        [dst0] "+r"(dst),                        
        [dst1] "+r"(dst1),                       
        [dst2] "+r"(dst2),                       
        [dst3] "+r"(dst3),                       
        [vl] "=&r"(vl),                          
        [src_step] "=&r"(src_step),              
        [dst_step] "=&r"(dst_step)               
      : [src_stride] "r"((ptrdiff_t)src_stride)  
      : RVV_VL_CLOBBER "vtype", "memory", "v8", "v9", "v10", "v11", "v12",
        "v13", "v14", "v15");
}
#endif  

#ifdef HAS_TRANSPOSEWXH_32_RVV


void TransposeWxH_32_RVV(const uint8_t* src,
                         int src_stride,
                         uint8_t* dst,
                         int dst_stride,
                         int width,
                         int height) {
  
  
  if (((uintptr_t)src | (uintptr_t)src_stride) & 3) {
    TransposeWxH_32_C(src, src_stride, dst, dst_stride, width, height);
    return;
  }
  while (width >= 4) {
    TransposeWx4_32_RVV(src, src_stride, dst, dst_stride, height);
    src += 16;
    dst += 4 * (ptrdiff_t)dst_stride;
    width -= 4;
  }
  while (width > 0) {
    const uint8_t* s_col = src;
    uint8_t* d_row = dst;
    int h = height;
    int vl;
    ptrdiff_t src_step;
    ptrdiff_t dst_step;
    asm volatile(
        "vsetvli  %[vl], %[h], e32, m8, ta, ma       \n"
        "slli     %[d_step], %[vl], 2                \n"
        "mul      %[s_step], %[vl], %[src_stride]    \n"
        "sub      %[h], %[h], %[vl]                  \n"
        "bltz     %[h], 2f                           \n"
        "1:                                          \n"
        "vsetvli  zero, %[vl], e32, m8, ta, ma       \n"
        "vlse32.v v8, (%[s]), %[src_stride]          \n"
        "add      %[s], %[s], %[s_step]              \n"
        "vsetvli  zero, %[d_step], e8, m8, ta, ma    \n"
        "vse8.v   v8, (%[d])                         \n"
        "add      %[d], %[d], %[d_step]              \n"
        "sub      %[h], %[h], %[vl]                  \n"
        "bgez     %[h], 1b                           \n"
        "2:                                          \n"
        "add      %[h], %[h], %[vl]                  \n"
        "beqz     %[h], 3f                           \n"
        "vsetvli  %[vl], %[h], e32, m8, ta, ma       \n"
        "vlse32.v v8, (%[s]), %[src_stride]          \n"
        "slli     %[d_step], %[vl], 2                \n"
        "vsetvli  zero, %[d_step], e8, m8, ta, ma    \n"
        "vse8.v   v8, (%[d])                         \n"
        "3:                                          \n"
        : [h] "+r"(h),                             
          [s] "+r"(s_col),                         
          [d] "+r"(d_row),                         
          [vl] "=&r"(vl),                          
          [s_step] "=&r"(src_step),                
          [d_step] "=&r"(dst_step)                 
        : [src_stride] "r"((ptrdiff_t)src_stride)  
        : RVV_VL_CLOBBER "vtype", "memory", "v8", "v9", "v10", "v11", "v12",
          "v13", "v14", "v15");
    src += 4;
    dst += (ptrdiff_t)dst_stride;
    width -= 1;
  }
}
#endif  

#ifdef HAS_TRANSPOSEWXH_16_RVV






void TransposeWxH_16_RVV(const uint16_t* src,
                         int src_stride,
                         uint16_t* dst,
                         int dst_stride,
                         int width,
                         int height) {
  int tile_w;
  int tile_h;
  asm volatile(
      "vsetvli %[tw], %[cw], e16, m2, ta, ma \n"
      "vsetvli %[th], %[ch], e32, m4, ta, ma \n"
      : [tw] "=&r"(tile_w), [th] "=r"(tile_h)
      : [cw] "r"(32), [ch] "r"(128)
      : RVV_VL_CLOBBER "vtype");
  const ptrdiff_t s_stride = (ptrdiff_t)src_stride * 2;
  const ptrdiff_t d_stride = (ptrdiff_t)dst_stride * 2;
  
  
  const ptrdiff_t t_stride = (ptrdiff_t)tile_w * 2 + 4;
  uint32_t tile[128 * 17] __attribute__((aligned(64)));

  if (width <= 0 || height <= 0) {
    return;
  }

  for (int y = 0; y < height; y += tile_h) {
    const int bh = (height - y) < tile_h ? (height - y) : tile_h;
    const uint8_t* s_strip = (const uint8_t*)src + (ptrdiff_t)y * s_stride;
    uint8_t* d_strip = (uint8_t*)(dst + y);
    for (int x = 0; x < width; x += tile_w) {
      const int bw = (width - x) < tile_w ? (width - x) : tile_w;
      const uint8_t* sp = s_strip + (ptrdiff_t)x * 2;
      uint8_t* dp = d_strip + (ptrdiff_t)x * d_stride;
      uint8_t* tp;
      int cnt;
      asm volatile(
          
          "vsetvli  zero, %[bw], e16, m2, ta, ma        \n"
          "mv       %[tp], %[tbase]                     \n"
          "addi     %[cnt], %[bh], -4                   \n"
          "bltz     %[cnt], 2f                          \n"
          "1:                                           \n"
          "vle16.v  v0, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vle16.v  v2, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vle16.v  v4, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vle16.v  v6, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vse16.v  v0, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "vse16.v  v2, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "vse16.v  v4, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "vse16.v  v6, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "addi     %[cnt], %[cnt], -4                  \n"
          "bgez     %[cnt], 1b                          \n"
          "2:                                           \n"
          "addi     %[cnt], %[cnt], 4                   \n"
          "beqz     %[cnt], 3f                          \n"
          "22:                                          \n"
          "vle16.v  v0, (%[sp])                         \n"
          "add      %[sp], %[sp], %[ss]                 \n"
          "vse16.v  v0, (%[tp])                         \n"
          "add      %[tp], %[tp], %[ts]                 \n"
          "addi     %[cnt], %[cnt], -1                  \n"
          "bnez     %[cnt], 22b                         \n"

          
          
          "3:                                           \n"
          "mv       %[tp], %[tbase]                     \n"
          "addi     %[cnt], %[bw], -4                   \n"
          "bltz     %[cnt], 40f                         \n"
          "31:                                          \n"
          "vsetvli  zero, %[bh], e32, m4, ta, ma        \n"
          "vlse32.v v8, (%[tp]), %[ts]                  \n"
          "addi     %[tp], %[tp], 4                     \n"
          "vlse32.v v12, (%[tp]), %[ts]                 \n"
          "addi     %[tp], %[tp], 4                     \n"
          "vsetvli  zero, %[bh], e16, m2, ta, ma        \n"
          "vnsrl.wi v16, v8, 0                          \n"
          "vnsrl.wi v18, v8, 16                         \n"
          "vnsrl.wi v20, v12, 0                         \n"
          "vnsrl.wi v22, v12, 16                        \n"
          "vse16.v  v16, (%[dp])                        \n"
          "add      %[dp], %[dp], %[ds]                 \n"
          "vse16.v  v18, (%[dp])                        \n"
          "add      %[dp], %[dp], %[ds]                 \n"
          "vse16.v  v20, (%[dp])                        \n"
          "add      %[dp], %[dp], %[ds]                 \n"
          "vse16.v  v22, (%[dp])                        \n"
          "add      %[dp], %[dp], %[ds]                 \n"
          "addi     %[cnt], %[cnt], -4                  \n"
          "bgez     %[cnt], 31b                         \n"

          
          "40:                                          \n"
          "addi     %[cnt], %[cnt], 4                   \n"
          "beqz     %[cnt], 6f                          \n"
          "vsetvli  zero, %[bh], e32, m4, ta, ma        \n"
          "vlse32.v v8, (%[tp]), %[ts]                  \n"
          "addi     %[tp], %[tp], 4                     \n"
          "vsetvli  zero, %[bh], e16, m2, ta, ma        \n"
          "vnsrl.wi v16, v8, 0                          \n"
          "vse16.v  v16, (%[dp])                        \n"
          "addi     %[cnt], %[cnt], -1                  \n"
          "beqz     %[cnt], 6f                          \n"
          "add      %[dp], %[dp], %[ds]                 \n"
          "vnsrl.wi v18, v8, 16                         \n"
          "vse16.v  v18, (%[dp])                        \n"
          "addi     %[cnt], %[cnt], -1                  \n"
          "beqz     %[cnt], 6f                          \n"
          "add      %[dp], %[dp], %[ds]                 \n"
          "vsetvli  zero, %[bh], e32, m4, ta, ma        \n"
          "vlse32.v v8, (%[tp]), %[ts]                  \n"
          "vsetvli  zero, %[bh], e16, m2, ta, ma        \n"
          "vnsrl.wi v16, v8, 0                          \n"
          "vse16.v  v16, (%[dp])                        \n"
          "6:                                           \n"
          : [sp] "+r"(sp),       
            [dp] "+r"(dp),       
            [tp] "=&r"(tp),      
            [cnt] "=&r"(cnt)     
          : [tbase] "r"(tile),   
            [bw] "r"(bw),        
            [bh] "r"(bh),        
            [ss] "r"(s_stride),  
            [ts] "r"(t_stride),  
            [ds] "r"(d_stride)   
          : RVV_VL_CLOBBER "vtype", "memory", "v0", "v1", "v2", "v3", "v4",
            "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14",
            "v15", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
    }
  }
}
#endif  

#ifdef HAS_TRANSPOSERGBWXH_RVV
#ifndef LIBYUV_USE_VLSEG




static const uint8_t kRvvRGBExpand[128] __attribute__((aligned(64))) = {
    0,  1,  2,  0,  3,  4,  5,  0,  6,  7,  8,  0,  9,  10, 11, 0,  12, 13, 14,
    0,  15, 16, 17, 0,  18, 19, 20, 0,  21, 22, 23, 0,  24, 25, 26, 0,  27, 28,
    29, 0,  30, 31, 32, 0,  33, 34, 35, 0,  36, 37, 38, 0,  39, 40, 41, 0,  42,
    43, 44, 0,  45, 46, 47, 0,  48, 49, 50, 0,  51, 52, 53, 0,  54, 55, 56, 0,
    57, 58, 59, 0,  60, 61, 62, 0,  63, 64, 65, 0,  66, 67, 68, 0,  69, 70, 71,
    0,  72, 73, 74, 0,  75, 76, 77, 0,  78, 79, 80, 0,  81, 82, 83, 0,  84, 85,
    86, 0,  87, 88, 89, 0,  90, 91, 92, 0,  93, 94, 95, 0,
};

static const uint8_t kRvvRGBPack[96] __attribute__((aligned(64))) = {
    0,   1,   2,   4,   5,   6,   8,   9,   10,  12,  13,  14,  16,  17,
    18,  20,  21,  22,  24,  25,  26,  28,  29,  30,  32,  33,  34,  36,
    37,  38,  40,  41,  42,  44,  45,  46,  48,  49,  50,  52,  53,  54,
    56,  57,  58,  60,  61,  62,  64,  65,  66,  68,  69,  70,  72,  73,
    74,  76,  77,  78,  80,  81,  82,  84,  85,  86,  88,  89,  90,  92,
    93,  94,  96,  97,  98,  100, 101, 102, 104, 105, 106, 108, 109, 110,
    112, 113, 114, 116, 117, 118, 120, 121, 122, 124, 125, 126,
};
#endif






void TransposeRGBWxH_RVV(const uint8_t* src,
                         int src_stride,
                         uint8_t* dst,
                         int dst_stride,
                         int width,
                         int height) {
  const ptrdiff_t s_stride = src_stride;
  const ptrdiff_t d_stride = dst_stride;
#ifdef LIBYUV_USE_VLSEG
  while (width > 0) {
    const uint8_t* s_col = src;
    uint8_t* d_row = dst;
    int h = height;
    int vl;
    ptrdiff_t s_step;
    ptrdiff_t d_step;
    asm volatile(
        "vsetvli     %[vl], %[h], e8, m2, ta, ma       \n"
        "slli        %[d_step], %[vl], 1               \n"
        "add         %[d_step], %[d_step], %[vl]       \n"
        "mul         %[s_step], %[vl], %[s_stride]     \n"
        "sub         %[h], %[h], %[vl]                 \n"
        "bltz        %[h], 2f                          \n"
        "1:                                            \n"
        "vlsseg3e8.v v8, (%[s]), %[s_stride]           \n"
        "add         %[s], %[s], %[s_step]             \n"
        "vsseg3e8.v  v8, (%[d])                        \n"
        "add         %[d], %[d], %[d_step]             \n"
        "sub         %[h], %[h], %[vl]                 \n"
        "bgez        %[h], 1b                          \n"
        "2:                                            \n"
        "add         %[h], %[h], %[vl]                 \n"
        "beqz        %[h], 3f                          \n"
        "vsetvli     %[vl], %[h], e8, m2, ta, ma       \n"
        "vlsseg3e8.v v8, (%[s]), %[s_stride]           \n"
        "vsseg3e8.v  v8, (%[d])                        \n"
        "3:                                            \n"
        : [h] "+r"(h),              
          [s] "+r"(s_col),          
          [d] "+r"(d_row),          
          [vl] "=&r"(vl),           
          [s_step] "=&r"(s_step),   
          [d_step] "=&r"(d_step)    
        : [s_stride] "r"(s_stride)  
        : RVV_VL_CLOBBER "vtype", "memory", "v8", "v9", "v10", "v11", "v12",
          "v13");
    src += 3;
    dst += d_stride;
    width -= 1;
  }
#else
  int tile_px;
  asm volatile("vsetvli %[vl], %[cap], e32, m1, ta, ma"
               : [vl] "=r"(tile_px)
               : [cap] "r"(32)
               : RVV_VL_CLOBBER "vtype");
  
  const ptrdiff_t t_stride = (ptrdiff_t)(tile_px + 1) * 4;
  const int tile_b4 = tile_px * 4;
  const int tile_b3 = tile_px * 3;
  uint32_t tile[32 * 33] __attribute__((aligned(64)));

  if (width <= 0 || height <= 0) {
    return;
  }

  for (int y = 0; y < height; y += tile_px) {
    const int bh = (height - y) < tile_px ? (height - y) : tile_px;
    const int bh3 = bh * 3;
    const uint8_t* s_strip = src + (ptrdiff_t)y * s_stride;
    uint8_t* d_strip = dst + (ptrdiff_t)y * 3;
    for (int x = 0; x < width; x += tile_px) {
      const int bw = (width - x) < tile_px ? (width - x) : tile_px;
      const int bw3 = bw * 3;
      const int bw4 = bw * 4;
      const uint8_t* sp = s_strip + (ptrdiff_t)x * 3;
      uint8_t* dp = d_strip + (ptrdiff_t)x * d_stride;
      uint8_t* tp;
      int cnt;
      asm volatile(
          "vsetvli     zero, %[tb4], e8, m1, ta, ma      \n"
          "vle8.v      v28, (%[kexp])                    \n"
          "vsetvli     zero, %[tb3], e8, m1, ta, ma      \n"
          "vle8.v      v29, (%[kpack])                   \n"

          
          "mv          %[tp], %[tbase]                   \n"
          "mv          %[cnt], %[bh]                     \n"
          "addi        %[cnt], %[cnt], -4                \n"
          "bltz        %[cnt], 2f                        \n"
          "1:                                            \n"
          "vsetvli     zero, %[bw3], e8, m1, ta, ma      \n"
          "vle8.v      v0, (%[sp])                       \n"
          "add         %[sp], %[sp], %[ss]               \n"
          "vle8.v      v1, (%[sp])                       \n"
          "add         %[sp], %[sp], %[ss]               \n"
          "vle8.v      v2, (%[sp])                       \n"
          "add         %[sp], %[sp], %[ss]               \n"
          "vle8.v      v3, (%[sp])                       \n"
          "add         %[sp], %[sp], %[ss]               \n"
          "vsetvli     zero, %[bw4], e8, m1, ta, ma      \n"
          "vrgather.vv v4, v0, v28                       \n"
          "vrgather.vv v5, v1, v28                       \n"
          "vrgather.vv v6, v2, v28                       \n"
          "vrgather.vv v7, v3, v28                       \n"
          "vse8.v      v4, (%[tp])                       \n"
          "add         %[tp], %[tp], %[ts]               \n"
          "vse8.v      v5, (%[tp])                       \n"
          "add         %[tp], %[tp], %[ts]               \n"
          "vse8.v      v6, (%[tp])                       \n"
          "add         %[tp], %[tp], %[ts]               \n"
          "vse8.v      v7, (%[tp])                       \n"
          "add         %[tp], %[tp], %[ts]               \n"
          "addi        %[cnt], %[cnt], -4                \n"
          "bgez        %[cnt], 1b                        \n"
          "2:                                            \n"
          "addi        %[cnt], %[cnt], 4                 \n"
          "beqz        %[cnt], 3f                        \n"
          "22:                                           \n"
          "vsetvli     zero, %[bw3], e8, m1, ta, ma      \n"
          "vle8.v      v0, (%[sp])                       \n"
          "add         %[sp], %[sp], %[ss]               \n"
          "vsetvli     zero, %[bw4], e8, m1, ta, ma      \n"
          "vrgather.vv v4, v0, v28                       \n"
          "vse8.v      v4, (%[tp])                       \n"
          "add         %[tp], %[tp], %[ts]               \n"
          "addi        %[cnt], %[cnt], -1                \n"
          "bnez        %[cnt], 22b                       \n"

          
          "3:                                            \n"
          "mv          %[tp], %[tbase]                   \n"
          "mv          %[cnt], %[bw]                     \n"
          "addi        %[cnt], %[cnt], -4                \n"
          "bltz        %[cnt], 5f                        \n"
          "4:                                            \n"
          "vsetvli     zero, %[bh], e32, m1, ta, ma      \n"
          "vlse32.v    v0, (%[tp]), %[ts]                \n"
          "addi        %[tp], %[tp], 4                   \n"
          "vlse32.v    v1, (%[tp]), %[ts]                \n"
          "addi        %[tp], %[tp], 4                   \n"
          "vlse32.v    v2, (%[tp]), %[ts]                \n"
          "addi        %[tp], %[tp], 4                   \n"
          "vlse32.v    v3, (%[tp]), %[ts]                \n"
          "addi        %[tp], %[tp], 4                   \n"
          "vsetvli     zero, %[bh3], e8, m1, ta, ma      \n"
          "vrgather.vv v4, v0, v29                       \n"
          "vrgather.vv v5, v1, v29                       \n"
          "vrgather.vv v6, v2, v29                       \n"
          "vrgather.vv v7, v3, v29                       \n"
          "vse8.v      v4, (%[dp])                       \n"
          "add         %[dp], %[dp], %[ds]               \n"
          "vse8.v      v5, (%[dp])                       \n"
          "add         %[dp], %[dp], %[ds]               \n"
          "vse8.v      v6, (%[dp])                       \n"
          "add         %[dp], %[dp], %[ds]               \n"
          "vse8.v      v7, (%[dp])                       \n"
          "add         %[dp], %[dp], %[ds]               \n"
          "addi        %[cnt], %[cnt], -4                \n"
          "bgez        %[cnt], 4b                        \n"
          "5:                                            \n"
          "addi        %[cnt], %[cnt], 4                 \n"
          "beqz        %[cnt], 6f                        \n"
          "55:                                           \n"
          "vsetvli     zero, %[bh], e32, m1, ta, ma      \n"
          "vlse32.v    v0, (%[tp]), %[ts]                \n"
          "addi        %[tp], %[tp], 4                   \n"
          "vsetvli     zero, %[bh3], e8, m1, ta, ma      \n"
          "vrgather.vv v4, v0, v29                       \n"
          "vse8.v      v4, (%[dp])                       \n"
          "add         %[dp], %[dp], %[ds]               \n"
          "addi        %[cnt], %[cnt], -1                \n"
          "bnez        %[cnt], 55b                       \n"
          "6:                                            \n"
          : [sp] "+r"(sp),              
            [dp] "+r"(dp),              
            [tp] "=&r"(tp),             
            [cnt] "=&r"(cnt)            
          : [tbase] "r"(tile),          
            [ss] "r"(s_stride),         
            [ds] "r"(d_stride),         
            [ts] "r"(t_stride),         
            [kexp] "r"(kRvvRGBExpand),  
            [kpack] "r"(kRvvRGBPack),   
            [bh] "r"(bh),               
            [bh3] "r"(bh3),             
            [bw] "r"(bw),               
            [bw3] "r"(bw3),             
            [bw4] "r"(bw4),             
            [tb3] "r"(tile_b3),         
            [tb4] "r"(tile_b4)          
          : RVV_VL_CLOBBER "vtype", "memory", "v0", "v1", "v2", "v3", "v4",
            "v5", "v6", "v7", "v28", "v29");
    }
  }
#endif  
}
#endif

#ifdef __cplusplus
}  
}  
#endif

#endif  
