/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateCosineEnvelope main_0200c574_usa_InterpolateCosineEnvelope
/* NAMES END */
typedef long long s64;
typedef unsigned short Angle;
extern "C" const short target_020ba9c0[];
extern "C" int InterpolateCosineEnvelope(int now, int start,
                                                           int end, int first,
                                                           int last) {
  int duration = end - start;
  int elapsed = now - start;
  int left = end - now;
  int delta = last - first;
  Angle phase = (elapsed << 16) / duration;
  int cosine = target_020ba9c0[2 * (phase >> 4) + 1];
  return last -
         ((s64)delta * cosine) * left * left / duration / duration / 4096;
}
