









#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../unit_test/unit_test.h"
#include "libyuv/convert_argb.h"
#include "libyuv/convert_from_argb.h"
#include "libyuv/cpu_id.h"
#include "libyuv/scale_argb.h"
#include "libyuv/scale_rgb.h"

namespace libyuv {

#define STRINGIZE(line) #line
#define FILELINESTR(file, line) file ":" STRINGIZE(line)

#if !defined(DISABLE_SLOW_TESTS) || defined(__x86_64__) || defined(__i386__)


#define ENABLE_FULL_TESTS
#endif


static int RGBTestFilter(int src_width,
                         int src_height,
                         int dst_width,
                         int dst_height,
                         FilterMode f,
                         int benchmark_iterations,
                         int disable_cpu_flags,
                         int benchmark_cpu_info) {
  if (!SizeValid(src_width, src_height, dst_width, dst_height)) {
    return 0;
  }

  int i, j;
  const int b = 0;  
  int64_t src_rgb_plane_size =
      (Abs(src_width) + b * 3) * (Abs(src_height) + b * 3) * 3LL;
  int src_stride_rgb = (b * 3 + Abs(src_width)) * 3;

  align_buffer_page_end(src_rgb, src_rgb_plane_size);
  if (!src_rgb) {
    printf("Skipped.  Alloc failed " FILELINESTR(__FILE__, __LINE__) "\n");
    return 0;
  }
  MemRandomize(src_rgb, src_rgb_plane_size);

  int64_t dst_rgb_plane_size = (dst_width + b * 3) * (dst_height + b * 3) * 3LL;
  int dst_stride_rgb = (b * 3 + dst_width) * 3;

  align_buffer_page_end(dst_rgb_c, dst_rgb_plane_size);
  align_buffer_page_end(dst_rgb_opt, dst_rgb_plane_size);
  if (!dst_rgb_c || !dst_rgb_opt) {
    printf("Skipped.  Alloc failed " FILELINESTR(__FILE__, __LINE__) "\n");
    return 0;
  }
  memset(dst_rgb_c, 2, dst_rgb_plane_size);
  memset(dst_rgb_opt, 3, dst_rgb_plane_size);

  
  MaskCpuFlags(disable_cpu_flags);  
  RGBScale(src_rgb + (src_stride_rgb * b) + b * 3, src_stride_rgb, src_width,
           src_height, dst_rgb_c + (dst_stride_rgb * b) + b * 3, dst_stride_rgb,
           dst_width, dst_height, f);
  MaskCpuFlags(benchmark_cpu_info);  
  RGBScale(src_rgb + (src_stride_rgb * b) + b * 3, src_stride_rgb, src_width,
           src_height, dst_rgb_opt + (dst_stride_rgb * b) + b * 3,
           dst_stride_rgb, dst_width, dst_height, f);

  MaskCpuFlags(disable_cpu_flags);  
  double c_time = get_time();
  RGBScale(src_rgb + (src_stride_rgb * b) + b * 3, src_stride_rgb, src_width,
           src_height, dst_rgb_c + (dst_stride_rgb * b) + b * 3, dst_stride_rgb,
           dst_width, dst_height, f);

  c_time = (get_time() - c_time);

  MaskCpuFlags(benchmark_cpu_info);  
  double opt_time = get_time();
  for (i = 0; i < benchmark_iterations; ++i) {
    RGBScale(src_rgb + (src_stride_rgb * b) + b * 3, src_stride_rgb, src_width,
             src_height, dst_rgb_opt + (dst_stride_rgb * b) + b * 3,
             dst_stride_rgb, dst_width, dst_height, f);
  }
  opt_time = (get_time() - opt_time) / benchmark_iterations;

  
  printf("filter %d - %8d us C - %8d us OPT\n", f,
         static_cast<int>(c_time * 1e6), static_cast<int>(opt_time * 1e6));

  
  
  
  
  int max_diff = 0;
  for (i = b; i < (dst_height + b); ++i) {
    for (j = b * 3; j < (dst_width + b) * 3; ++j) {
      int abs_diff = Abs(dst_rgb_c[(i * dst_stride_rgb) + j] -
                         dst_rgb_opt[(i * dst_stride_rgb) + j]);
      if (abs_diff > max_diff) {
        max_diff = abs_diff;
      }
    }
  }

  free_aligned_buffer_page_end(dst_rgb_c);
  free_aligned_buffer_page_end(dst_rgb_opt);
  free_aligned_buffer_page_end(src_rgb);
  return max_diff;
}



#define DX(x, nom, denom) static_cast<int>((Abs(x) / nom) * nom)
#define SX(x, nom, denom) static_cast<int>((x / nom) * denom)

#define TEST_FACTOR1(name, filter, nom, denom, max_diff)                     \
  TEST_F(LibYUVScaleTest, RGBScaleDownBy##name##_##filter) {                 \
    int diff = RGBTestFilter(                                                \
        SX(benchmark_width_, nom, denom), SX(benchmark_height_, nom, denom), \
        DX(benchmark_width_, nom, denom), DX(benchmark_height_, nom, denom), \
        kFilter##filter, benchmark_iterations_, disable_cpu_flags_,          \
        benchmark_cpu_info_);                                                \
    ASSERT_LE(diff, max_diff);                                               \
  }

#if defined(ENABLE_FULL_TESTS)

#define TEST_FACTOR(name, nom, denom)         \
  TEST_FACTOR1(name, None, nom, denom, 0)     \
  TEST_FACTOR1(name, Linear, nom, denom, 0)   \
  TEST_FACTOR1(name, Bilinear, nom, denom, 0) \
  TEST_FACTOR1(name, Box, nom, denom, 0)
#else

#define TEST_FACTOR(name, nom, denom) \
  TEST_FACTOR1(name, Bilinear, nom, denom, 0)
#endif

TEST_FACTOR(2, 1, 2)
#ifndef DISABLE_SLOW_TESTS
TEST_FACTOR(4, 1, 4)

TEST_FACTOR(3by4, 3, 4)
TEST_FACTOR(3by8, 3, 8)
TEST_FACTOR(3, 1, 3)
#endif
#undef TEST_FACTOR1
#undef TEST_FACTOR
#undef SX
#undef DX

#define TEST_SCALETO1(name, width, height, filter, max_diff)                 \
  TEST_F(LibYUVScaleTest, name##To##width##x##height##_##filter) {           \
    int diff = RGBTestFilter(benchmark_width_, benchmark_height_, width,     \
                             height, kFilter##filter, benchmark_iterations_, \
                             disable_cpu_flags_, benchmark_cpu_info_);       \
    ASSERT_LE(diff, max_diff);                                               \
  }                                                                          \
  TEST_F(LibYUVScaleTest, name##From##width##x##height##_##filter) {         \
    int diff = RGBTestFilter(width, height, Abs(benchmark_width_),           \
                             Abs(benchmark_height_), kFilter##filter,        \
                             benchmark_iterations_, disable_cpu_flags_,      \
                             benchmark_cpu_info_);                           \
    ASSERT_LE(diff, max_diff);                                               \
  }

#if defined(ENABLE_FULL_TESTS)

#define TEST_SCALETO(name, width, height)       \
  TEST_SCALETO1(name, width, height, None, 0)   \
  TEST_SCALETO1(name, width, height, Linear, 0) \
  TEST_SCALETO1(name, width, height, Bilinear, 0)
#else
#define TEST_SCALETO(name, width, height) \
  TEST_SCALETO1(name, width, height, Bilinear, 0)
#endif

TEST_SCALETO(RGBScale, 640, 360)
#ifndef DISABLE_SLOW_TESTS
TEST_SCALETO(RGBScale, 1, 1)
TEST_SCALETO(RGBScale, 256, 144) 
TEST_SCALETO(RGBScale, 320, 240)
TEST_SCALETO(RGBScale, 569, 480)
TEST_SCALETO(RGBScale, 1280, 720)
TEST_SCALETO(RGBScale, 1920, 1080)
#endif  
#undef TEST_SCALETO1
#undef TEST_SCALETO

#define TEST_SCALESWAPXY1(name, filter, max_diff)                      \
  TEST_F(LibYUVScaleTest, name##SwapXY_##filter) {                     \
    int diff = RGBTestFilter(benchmark_width_, benchmark_height_,      \
                             benchmark_height_, benchmark_width_,      \
                             kFilter##filter, benchmark_iterations_,   \
                             disable_cpu_flags_, benchmark_cpu_info_); \
    ASSERT_LE(diff, max_diff);                                         \
  }

#if defined(ENABLE_FULL_TESTS)

TEST_SCALESWAPXY1(RGBScale, None, 0)
TEST_SCALESWAPXY1(RGBScale, Linear, 0)
TEST_SCALESWAPXY1(RGBScale, Bilinear, 0)
#else
TEST_SCALESWAPXY1(RGBScale, Bilinear, 0)
#endif
#undef TEST_SCALESWAPXY1

TEST_F(LibYUVScaleTest, RGBTest3x) {
  const int kSrcStride = 480 * 3;
  const int kDstStride = 160 * 3;
  const int kSize = kSrcStride * 3;
  align_buffer_page_end(orig_pixels, kSize);
  for (int i = 0; i < 480 * 3; ++i) {
    orig_pixels[i * 3 + 0] = i;
    orig_pixels[i * 3 + 1] = 255 - i;
  }
  align_buffer_page_end(dest_pixels, kDstStride);

  int iterations160 = (benchmark_width_ * benchmark_height_ + (160 - 1)) / 160 *
                      benchmark_iterations_;
  for (int i = 0; i < iterations160; ++i) {
    RGBScale(orig_pixels, kSrcStride, 480, 3, dest_pixels, kDstStride, 160, 1,
             kFilterBilinear);
  }

  ASSERT_EQ(225, dest_pixels[0]);
  ASSERT_EQ(255 - 225, dest_pixels[1]);

  RGBScale(orig_pixels, kSrcStride, 480, 3, dest_pixels, kDstStride, 160, 1,
           kFilterNone);

  ASSERT_EQ(225, dest_pixels[0]);
  ASSERT_EQ(255 - 225, dest_pixels[1]);

  free_aligned_buffer_page_end(dest_pixels);
  free_aligned_buffer_page_end(orig_pixels);
}

TEST_F(LibYUVScaleTest, RGBTest4x) {
  const int kSrcStride = 640 * 3;
  const int kDstStride = 160 * 3;
  const int kSize = kSrcStride * 4;
  align_buffer_page_end(orig_pixels, kSize);
  for (int i = 0; i < 640 * 4; ++i) {
    orig_pixels[i * 3 + 0] = i;
    orig_pixels[i * 3 + 1] = 255 - i;
  }
  align_buffer_page_end(dest_pixels, kDstStride);

  int iterations160 = (benchmark_width_ * benchmark_height_ + (160 - 1)) / 160 *
                      benchmark_iterations_;
  for (int i = 0; i < iterations160; ++i) {
    RGBScale(orig_pixels, kSrcStride, 640, 4, dest_pixels, kDstStride, 160, 1,
             kFilterBilinear);
  }

  ASSERT_EQ(66, dest_pixels[0]);
  ASSERT_EQ(190, dest_pixels[1]);

  RGBScale(orig_pixels, kSrcStride, 64, 4, dest_pixels, kDstStride, 16, 1,
           kFilterNone);

  ASSERT_EQ(2, dest_pixels[0]);  
  ASSERT_EQ(255 - 2, dest_pixels[1]);

  free_aligned_buffer_page_end(dest_pixels);
  free_aligned_buffer_page_end(orig_pixels);
}

TEST_F(LibYUVScaleTest, RGBScaleMatchesReference) {
  static const struct {
    int src_w;
    int src_h;
    int dst_w;
    int dst_h;
  } kCases[] = {
      {128, 64, 64, 32},     
      {256, 128, 64, 32},    
      {384, 192, 64, 32},    
      {512, 256, 64, 32},    
      {300, 150, 100, 50},   
      {130, 66, 65, 33},     
      {514, 34, 257, 17},    
      {1026, 20, 513, 10},   
      {257, 131, 129, 67},   
      {65, 33, 257, 131},    
      {64, 32, 128, 64},     
      {129, 65, 129, 65},    
      {129, 65, 129, 97},    
      {129, 97, 129, 65},    
      {200, 150, 150, 112},  
      {600, 400, 3, 2},      
      {120, 4, 4200, 12},    
      {129, -65, 65, 33},    
      {1, 1, 5, 5},          
      {5, 5, 1, 1},          
  };
  static const FilterMode kFilters[] = {
      kFilterNone,
      kFilterLinear,
      kFilterBilinear,
      kFilterBox,
  };

  for (size_t c = 0; c < sizeof(kCases) / sizeof(kCases[0]); ++c) {
    int src_w = kCases[c].src_w;
    int src_h = kCases[c].src_h;
    int abs_src_h = Abs(src_h);
    int dst_w = kCases[c].dst_w;
    int dst_h = kCases[c].dst_h;
    int src_stride = src_w * 3 + 7;  
    int dst_stride = dst_w * 3 + 5;  
    size_t src_size = static_cast<size_t>(src_stride) * abs_src_h;
    size_t dst_size = static_cast<size_t>(dst_stride) * dst_h;

    align_buffer_page_end(src_rgb, src_size);
    align_buffer_page_end(dst_new, dst_size);
    align_buffer_page_end(dst_ref, dst_size);
    align_buffer_page_end(src_argb, static_cast<size_t>(src_w) * abs_src_h * 4);
    align_buffer_page_end(dst_argb, static_cast<size_t>(dst_w) * dst_h * 4);

    MemRandomize(src_rgb, src_size);

    for (size_t fi = 0; fi < sizeof(kFilters) / sizeof(kFilters[0]); ++fi) {
      FilterMode f = kFilters[fi];
      memset(dst_new, 0x5a, dst_size);
      memset(dst_ref, 0xa5, dst_size);

      ASSERT_EQ(0, RGBScale(src_rgb, src_stride, src_w, src_h, dst_new,
                            dst_stride, dst_w, dst_h, f));

      
      ASSERT_EQ(0, RGB24ToARGB(src_rgb, src_stride, src_argb, src_w * 4, src_w,
                               src_h));
      ASSERT_EQ(0, ARGBScale(src_argb, src_w * 4, src_w, abs_src_h, dst_argb,
                             dst_w * 4, dst_w, dst_h, f));
      ASSERT_EQ(0, ARGBToRGB24(dst_argb, dst_w * 4, dst_ref, dst_stride, dst_w,
                               dst_h));

      for (int y = 0; y < dst_h; ++y) {
        for (int x = 0; x < dst_w * 3; ++x) {
          ASSERT_EQ(dst_ref[y * dst_stride + x], dst_new[y * dst_stride + x])
              << "case=" << c << " (" << src_w << "x" << src_h << "->" << dst_w
              << "x" << dst_h << ") filter=" << f << " y=" << y << " x=" << x;
        }
      }
    }

    free_aligned_buffer_page_end(dst_argb);
    free_aligned_buffer_page_end(src_argb);
    free_aligned_buffer_page_end(dst_ref);
    free_aligned_buffer_page_end(dst_new);
    free_aligned_buffer_page_end(src_rgb);
  }
}

}  
