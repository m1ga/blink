#ifndef BLINK_PUN_H_
#define BLINK_PUN_H_
#include "blink/types.h"

union FloatPun {
  float f;
  u32 i;
};

union DoublePun {
  double f;
  u64 i;
};

union FloatVectorPun {
  union FloatPun u[4];
  float f[4];
};

union DoubleVectorPun {
  union DoublePun u[2];
  double f[2];
};

#include <math.h>

// x86 SSE produces the negative "real indefinite" QNaN (0xFFF8...) for invalid
// operations; the arm64 host produces a positive default NaN. Canonicalize.
static inline double X86DefaultNan(double r, double x, double y) {
  if (isnan(r) && !isnan(x) && !isnan(y)) {
    union DoublePun u;
    u.i = 0xFFF8000000000000ull;
    return u.f;
  }
  return r;
}
static inline float X86DefaultNanf(float r, float x, float y) {
  if (isnan(r) && !isnan(x) && !isnan(y)) {
    union FloatPun u;
    u.i = 0xFFC00000u;
    return u.f;
  }
  return r;
}



// Return the x86 result of sqrt as raw bits. LLVM treats the sign of a NaN
// as unspecified and folds `x < 0 ? 0xFFF8... : bits(sqrt(x))` back into a
// bare sqrt, so the sqrt result is passed through an asm barrier before the
// sign test: the compiler can then no longer prove it is a NaN.
static inline u64 X86SqrtBits(double x) {
  union DoublePun u;
  u.f = sqrt(x);
  __asm__("" : "+r"(u.i));
  if (x < 0) u.i = 0xFFF8000000000000ull;
  return u.i;
}
static inline u32 X86SqrtBitsf(float x) {
  union FloatPun u;
  u.f = sqrtf(x);
  __asm__("" : "+r"(u.i));
  if (x < 0) u.i = 0xFFC00000u;
  return u.i;
}

#endif /* BLINK_PUN_H_ */
