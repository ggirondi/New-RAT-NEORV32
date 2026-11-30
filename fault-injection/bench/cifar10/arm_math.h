/* Minimal stand-in for CMSIS-DSP arm_math.h, so that CMSIS-NN (5.7.0) builds for a non-Arm
   processor (RISC-V). Only the types, status codes and the saturation helpers used by the
   CMSIS-NN reference C code are provided; ARM_MATH_DSP is NOT defined, so CMSIS-NN uses its
   plain C path (no SIMD intrinsics). */
#ifndef ARM_MATH_H_PORT
#define ARM_MATH_H_PORT
#include <stdint.h>
#include <string.h>
#include <limits.h>

typedef int8_t  q7_t;
typedef int16_t q15_t;
typedef int32_t q31_t;
typedef int64_t q63_t;
typedef float   float32_t;

typedef enum {
  ARM_MATH_SUCCESS = 0, ARM_MATH_ARGUMENT_ERROR = -1, ARM_MATH_LENGTH_ERROR = -2,
  ARM_MATH_SIZE_MISMATCH = -3, ARM_MATH_NANINF = -4, ARM_MATH_SINGULAR = -5,
  ARM_MATH_TEST_FAILURE = -6
} arm_status;

#define Q31_MAX ((q31_t)0x7FFFFFFF)
#define Q31_MIN ((q31_t)0x80000000)
#define Q15_MAX ((q15_t)0x7FFF)
#define Q15_MIN ((q15_t)0x8000)
#define Q7_MAX  ((q7_t)0x7F)
#define Q7_MIN  ((q7_t)0x80)
#ifndef __RESTRICT
#define __RESTRICT __restrict
#endif
#ifndef __STATIC_FORCEINLINE
#define __STATIC_FORCEINLINE static inline __attribute__((always_inline))
#endif
#ifndef __STATIC_INLINE
#define __STATIC_INLINE static inline
#endif

/* signed / unsigned saturation to 'bits' bits, as the Arm SSAT/USAT instructions */
__STATIC_FORCEINLINE int32_t __SSAT(int32_t val, uint32_t bits) {
  const int32_t max = (int32_t)((1U << (bits - 1U)) - 1U);
  const int32_t min = -1 - max;
  return val > max ? max : (val < min ? min : val);
}
__STATIC_FORCEINLINE uint32_t __USAT(int32_t val, uint32_t bits) {
  const uint32_t max = (1U << bits) - 1U;
  return val > (int32_t)max ? max : (val < 0 ? 0U : (uint32_t)val);
}
#endif
