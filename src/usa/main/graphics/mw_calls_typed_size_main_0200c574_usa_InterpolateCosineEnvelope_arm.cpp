/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateCosineEnvelope main_0200c574_usa_InterpolateCosineEnvelope
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
typedef long long s64;
typedef unsigned short Angle;      /* 0x10000 a full turn */
/* The SDK's sine/cosine table: {sin, cos} pairs, 4096 steps a turn. */
extern "C" const short FX_SinCosTable_[];

/* Motion curve 6 (MOTION_CURVE_WOBBLE): `last` minus (last - first) times
 * the cosine of one full turn over [start, end], scaled down by the square
 * of the time left. Starts at `first`, swings around `last` and settles
 * on it. */
extern "C" int InterpolateCosineEnvelope(int x, int start, int end,
                                         int first, int last) {
  int duration = end - start;
  int elapsed = x - start;
  int left = end - x;
  int delta = last - first;
  Angle phase = (elapsed << 16) / duration;
  int cosine = FX_SinCosTable_[2 * (phase >> 4) + 1];
  return last -
         ((s64)delta * cosine) * left * left / duration / duration / 4096;
}
