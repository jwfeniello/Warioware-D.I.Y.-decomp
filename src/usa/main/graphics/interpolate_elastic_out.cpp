/* Motion curve 9 (MOTION_CURVE_ELASTIC): the usual "elastic out" easing, in
 * floats: shoots past `last` and swings around it with a period of a quarter
 * of the time, each swing smaller. */
extern "C" double pow(double base, double exponent);
extern "C" double sin(double angle);

extern "C" int InterpolateElasticOut(int x, int start, int end,
                                     int first, int last) {
  if (x == end)
    return last;
  float duration = end - start;
  float change = last - first;
  float t = x - start;
  float periods = 0.25f;
  float phase = 0.3f;
  float period = duration * periods;
  float shift = period * phase;
  t /= duration;
  double decay = pow(2.0, -10.0f * t);
  double angle = 2 * 3.141592 * (t * duration - shift);
  float value = change + change * decay * sin(angle / period);
  return (int)(value + first);
}
