/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateSquaredPhaseEnvelope main_0200c614_usa_InterpolateSquaredPhaseEnvelope
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
typedef long long s64;
typedef unsigned short Angle;
extern "C" const short FX_SinCosTable_[];
extern "C" int
InterpolateSquaredPhaseEnvelope(int now, int start, int end,
                                                  int first, int last) {
  int duration = end - start;
  int elapsed = now - start;
  int left = end - now;
  int delta = last - first;
  Angle phase = (elapsed * (elapsed << 16)) / duration / duration;
  int cosine = FX_SinCosTable_[2 * (phase >> 4) + 1];
  return last -
         ((s64)delta * cosine) * left * left / duration / duration / 4096;
}
