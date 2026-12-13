/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateQuadraticInOut main_0200ca50_usa_InterpolateQuadraticInOut
#define InterpolateQuadratic target_0200c4e8
/* NAMES END */
extern "C" int InterpolateQuadratic(int, int, int, int, int);

/* Motion curve 11 (MOTION_CURVE_EASE_IN_OUT): quadratic ease-in to the
 * middle value over the first half, then the same mirrored over the
 * second. The second half measures from 0, not from `start`, so it is
 * only right for start = 0. */
extern "C" int InterpolateQuadraticInOut(int x, int start, int end,
                                         int first, int last) {
  int mid = (start + end) / 2;
  if (x < mid)
    return InterpolateQuadratic(x, start, mid, first, (first + last) / 2);
  x -= mid;
  return InterpolateQuadratic(mid - x, 0, mid, last, (first + last) / 2);
}
