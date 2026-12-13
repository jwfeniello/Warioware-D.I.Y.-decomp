/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateSquaredPhaseEnvelope main_0200c614_usa_InterpolateSquaredPhaseEnvelope
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
typedef long long s64;
typedef unsigned short Angle;      /* 0x10000 a full turn */
/* The SDK's sine/cosine table: {sin, cos} pairs, 4096 steps a turn. */
extern "C" const short FX_SinCosTable_[];

/* Motion curve 7 (MOTION_CURVE_WOBBLE_FAST): as curve 6
 * (InterpolateCosineEnvelope) with the phase growing with the square of
 * the progress, so the swings get faster. */
extern "C" int InterpolateSquaredPhaseEnvelope(int x, int start, int end,
                                               int first, int last) {
  int duration = end - start;
  int elapsed = x - start;
  int left = end - x;
  int delta = last - first;
  Angle phase = (elapsed * (elapsed << 16)) / duration / duration;
  int cosine = FX_SinCosTable_[2 * (phase >> 4) + 1];
  return last -
         ((s64)delta * cosine) * left * left / duration / duration / 4096;
}
