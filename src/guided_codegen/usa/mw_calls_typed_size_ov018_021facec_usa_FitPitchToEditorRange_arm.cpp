typedef signed char s8;
typedef unsigned char u8;
extern "C" s8 target_021fac44(u8 *, int, int, int);

extern "C" int ov018_021facec_usa_FitPitchToEditorRange(u8 *s, int pitch,
                                                        int base, int tol) {
  s8 step = target_021fac44(s, pitch, base, tol);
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
