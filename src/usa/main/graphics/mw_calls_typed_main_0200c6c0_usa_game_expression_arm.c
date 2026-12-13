/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EvaluateCubicCurve main_0200c6c0_usa_game_expression
#define _s32_div_f target_020b3f68_a2
/* NAMES END */
typedef long long s64;
typedef unsigned long long u64;
/* The runtime's division, quotient in the low word. */
extern u64 _s32_div_f(int, int);
/* 0x020b3d50: the runtime's signed 64-bit division (_ll_div). */
s64 target_020b3d50(s64, s64);

/* Motion curve 8 (MOTION_CURVE_OVERSHOOT): with u = (x - end) / (end -
 * start), from -1 to 0, maps onto first + (last - first) * (3u^3 + 2u^2 +
 * 1) in 20.12 fixed point; the value passes `last` and comes back to it.
 * `start` is taken as unsigned 16 bits. */
int EvaluateCubicCurve(int x, unsigned short start, int end, int first, int last)
{
  s64 product;
  int cubic;
  int fromEnd;
  int duration;
  u64 threeU;
  u64 squared;

  fromEnd = x - end;
  duration = end - (unsigned int)start;
  threeU = _s32_div_f(fromEnd * 0x3000, duration);
  squared = _s32_div_f(fromEnd * fromEnd * 0x1000, duration);
  squared = _s32_div_f((int)squared, duration);
  cubic = ((int)threeU + 0x2000) * (int)squared;
  /* cubic / 4096 + 1.0; written as `cubic / 0x1000` it compiles differently */
  product = (s64)(last - first) *
          (s64)(((int)(cubic + ((unsigned int)(cubic >> 0xb) >> 0x14)) >> 0xc) + 0x1000);
  s64 value = target_020b3d50(product, 0x1000);
  return (int)((s64)first + value);
}
