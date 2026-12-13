/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateBounceOut main_0200c8a8_usa_InterpolateBounceOut
/* NAMES END */

/* Motion curve 10 (MOTION_CURVE_BOUNCE): the usual "bounce out" easing,
 * in floats: reaches `last` at 4/11 of the time, then bounces back three
 * times, each bounce lower (the constants are 4/11, 8/11, 10/11 and the
 * middles 6/11, 9/11, 10.5/11 of each bounce). */
extern "C" int InterpolateBounceOut(int x, int start, int end,
                                    int first, int last) {
  if (x == end)
    return last;
  float duration = end - start;
  float change = last - first;
  float t = (x - start) / duration;
  float value;
  if (t < 0.3636363744735718f) {
    value = change * (7.5625f * t * t);
  } else if (t < 0.7272727489471436f) {
    t -= 0.5454545617103577f;
    value = change * (0.75f + 7.5625f * t * t);
  } else if (t < 0.9090909361839294f) {
    t -= 0.8181818127632141f;
    value = change * (0.9375f + 7.5625f * t * t);
  } else {
    t -= 0.9545454382896423f;
    value = change * (0.984375f + 7.5625f * t * t);
  }
  return (int)(value + first);
}
