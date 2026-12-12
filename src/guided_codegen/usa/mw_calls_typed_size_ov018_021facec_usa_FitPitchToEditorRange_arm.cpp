/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FitPitchToEditorRange ov018_021facec_usa_FitPitchToEditorRange
#define ComputeOctaveShiftTowardPitch target_021fac44
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
extern "C" s8 ComputeOctaveShiftTowardPitch(u8 *, int, int, int);

extern "C" int FitPitchToEditorRange(u8 *s, int pitch,
                                                        int base, int tol) {
  s8 step = ComputeOctaveShiftTowardPitch(s, pitch, base, tol);
  int lo = (s8)s[0x351b] - 17;
  if (base + step < lo)
    step = (s8)(step + 12);
  int hi = (s8)s[0x351a] + 17;
  if (base + step > hi)
    step = (s8)(step - 12);
  int key = base + step;
  int diff = pitch - key;
  if (diff > tol || diff < -tol)
    return -1;
  if (key > 24 || key > hi)
    return -1;
  if (key < 0 || key < lo)
    return -1;
  return step;
}
