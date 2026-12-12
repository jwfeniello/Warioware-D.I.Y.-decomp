/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateCubicInOut main_0200cab0_usa_InterpolateCubicInOut
#define CubicInterpolate target_0200c51c
/* NAMES END */
extern "C" int CubicInterpolate(int, int, int, int, int);

extern "C" int InterpolateCubicInOut(int x, int start,
                                                       int end, int first,
                                                       int last) {
  int mid = (start + end) / 2;
  if (x < mid)
    return CubicInterpolate(x, start, mid, first, (first + last) / 2);
  x -= mid;
  return CubicInterpolate(mid - x, 0, mid, last, (first + last) / 2);
}
