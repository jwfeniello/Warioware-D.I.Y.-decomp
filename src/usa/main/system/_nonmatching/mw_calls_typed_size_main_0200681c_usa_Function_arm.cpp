/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StreamEffectPitchUp main_0200681c_usa_Function
#define _s32_div_f target_020b3f68
#define HwDivide64ThenConvert target_0208f6d8
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

struct EchoState {
  u32 counter;
  u8 level;
  u8 pad[3];
  s16 *bufA;
  s16 *bufB;
};

extern "C" int _s32_div_f(int, int);
extern "C" int HwDivide64ThenConvert(int, int);

/* SOUND_EFFECT_5 of the sound stream: raises the pitch. Each block is squeezed
 * to a shorter time (level 127 makes it half as long), faded in and out, and
 * laid over the end of the block before, so that the sound stays continuous;
 * the result is scaled and clipped. `left` and `right` are `len` bytes of
 * 16-bit samples, changed in place. */
extern "C" void StreamEffectPitchUp(s16 *left, s16 *right, u32 len,
                                           int flag, EchoState *st) {
  if (flag != 0 || st == 0 || st->bufA == 0 || st->bufB == 0)
    return;
  st->counter++;
  if (st->counter >= 15)
    st->counter = 0;
  u32 cur = st->counter;
  u32 nxt = (cur + 1) % 15;
  u32 nOff = (nxt * 0x444) >> 1;
  u32 cOff = (cur * 0x444) >> 1;
  s16 *bufA = st->bufA;
  s16 *bufB = st->bufB;
  int h = _s32_div_f(st->level << 12, 0x7f) >> 1;
  u32 half = len >> 1;
  int scale = 0x1000 - h;
  int n = (int)(half * scale) >> 12;
  int ramp = n / 4;
  u32 quarter = half >> 1;
  u32 i;
  for (i = 0; i < half; i++) {
    bufA[nOff + i] = 0;
    bufB[nOff + i] = 0;
  }
  int rampEnd = n - ramp;
  s16 *cA = bufA + cOff;
  s16 *cB = bufB + cOff;
  s16 *nA = bufA + nOff;
  s16 *nB = bufB + nOff;
  for (int k = 0; k < n; k++) {
    int g = scale;
    if (k < ramp)
      g = _s32_div_f(scale * k, ramp);
    if (k > rampEnd)
      g = _s32_div_f(g * (n - k), ramp);
    int p = HwDivide64ThenConvert(k << 12, scale);
    int pos = p >> 12;
    if (half <= (u32)pos)
      break;
    s16 l = left[pos];
    s16 r = right[pos];
    if ((u32)(pos + 1) < half) {
      int frac = p - (pos << 12);
      l = (s16)(l + (frac * (left[pos + 1] - l)) / 4096);
      r = (s16)(r + (frac * (right[pos + 1] - r)) / 4096);
    }
    nA[k] = (l * g) / 4096;
    nB[k] = (r * g) / 4096;
    if (k < (int)quarter) {
      cA[k + quarter] = nA[k];
      cB[k + quarter] = nB[k];
    }
  }
  int mix = (h * 3) / 4 + 0xc00;
  for (i = 0; i < half; i++) {
    int a = (nA[i] + (cA[i] * 3) / 4) * mix / 4096;
    int b = (nB[i] + (cB[i] * 3) / 4) * mix / 4096;
    if (a > 0x7fff)
      a = 0x7fff;
    else if (a < -0x8000)
      a = -0x8000;
    if (b > 0x7fff)
      b = 0x7fff;
    else if (b < -0x8000)
      b = -0x8000;
    left[i] = a;
    right[i] = b;
  }
  int j;
  for (j = 0; j < (int)quarter; j++) {
    nA[j] = nA[quarter + j];
    nB[j] = nB[quarter + j];
  }
  for (u32 m = quarter; m < half; m++) {
    nA[m] = 0;
    nB[m] = 0;
  }
}
