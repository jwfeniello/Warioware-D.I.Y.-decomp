/* 0x020b3d50: the runtime's signed 64-bit division (_ll_div). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CubicInterpolate main_0200c51c_usa_record_copies
/* NAMES END */
extern long long target_020b3d50(long long, long long);

/* Motion curve 3 (MOTION_CURVE_EASE_IN_CUBIC): maps `x` in [start, end]
 * onto [first, last] by the cube of the progress. */
int CubicInterpolate(int x, int start, int end, int first, int last) {
  int elapsed = x - start, duration = end - start;
  long long product = (long long)(last - first) * (elapsed * elapsed * elapsed);
  return (int)((long long)first +
               target_020b3d50(product, (long long)(duration * duration * duration)));
}
