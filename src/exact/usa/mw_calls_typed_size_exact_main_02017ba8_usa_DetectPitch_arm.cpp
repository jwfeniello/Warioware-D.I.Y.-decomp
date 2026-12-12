/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DetectPitch main_02017ba8_usa_DetectPitch
#define ResetPitchDetector target_02017b60
#define MATH_FFT target_020a6680
#define FX_Sqrt target_0208f6f8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef long long s64;

struct PitchState {
  u8 pad0[0x184];
  int window[256];         // 0x184
  int fft[256][2];         // 0x584
  int magnitude[128];      // 0xd84
  int frequency;           // 0xf84
  int note;                // 0xf88
  int cents;               // 0xf8c
  int peak;                // 0xf90
  int bin;                 // 0xf94
  int centroid;            // 0xf98
  int magThreshold;        // 0xf9c
  int ampThreshold;        // 0xfa0
};

extern "C" void ResetPitchDetector(PitchState *, short *);
extern "C" void MATH_FFT(int (*)[2], int, PitchState *);
// The sqrt helper pushes r3 only for stack alignment; the harness counts that as an input,
// so the fourth argument passes the value retail leaves in r3 (the last |sample|).
extern "C" int FX_Sqrt(int);
extern "C" u16 target_020b757c[];

extern "C" void DetectPitch(PitchState *st, short *samples) {
  int i;
  int v;
  int first = -1;
  int last = -1;
  ResetPitchDetector(st, samples);
  st->peak = 0;
  for (i = 0; i < 256; i++) {
    if (samples[i] < 0)
      v = -samples[i];
    else
      v = samples[i];
    if (v > st->peak) {
      st->peak = v;
      if (first < 0 && v > st->ampThreshold)
        first = i;
    }
    if (v > st->ampThreshold)
      last = i;
  }
  if (first > 0x40)
    return;
  if (last < 0xc0)
    return;
  if (st->peak <= st->ampThreshold)
    return;
  for (int k = 0; k < 256; k++) {
    int i2 = k * 2;
    (&st->fft[0][0])[i2] = (samples[k] * st->window[k]) / st->peak;
    (&st->fft[0][0])[i2 + 1] = 0;
  }
  MATH_FFT(st->fft, 8, st);
  st->magnitude[0] = 0;
  for (i = 1; i < 128; i++) {
    int re = st->fft[i][0], im = st->fft[i][1];
    st->magnitude[i] = FX_Sqrt(re * re + im * im);
  }
  int j;
  for (j = 3; j <= 0x7d; j++) {
    if (st->magnitude[j] < st->magThreshold / 2)
      break;
  }
  st->bin = 0;
  for (; j <= 0x7d; j++) {
    int cur = st->magnitude[j];
    int best = st->magnitude[st->bin];
    if (cur >= st->magThreshold && cur > best)
      st->bin = j;
    if (best >= st->magThreshold && cur < st->magThreshold)
      break;
  }
  if (st->bin == 0)
    return;
  s64 sum = 0, weighted = 0;
  for (int k = st->bin - 2; k <= st->bin + 2; k++) {
    weighted += (s64)k * st->magnitude[k];
    sum += st->magnitude[k];
  }
  int c = (int)((weighted << 12) / sum);
  st->centroid = c;
  st->frequency = (int)(((s64)c * 4000 + 0x80000) / 0x100000);
  int n;
  const u16 *tbl = target_020b757c;
  for (n = 1; n < 0x7f; n++) {
    if (st->frequency < tbl[n])
      break;
  }
  int lo = n - 1;
  int f1 = tbl[n];
  int f0 = tbl[lo];
  int f = st->frequency;
  int scaled;
  if (f0 == f1)
    scaled = lo * 100;
  else
    scaled = lo * 100 + ((f - f0) * ((n - lo) * 100)) / (f1 - f0);
  st->note = (scaled + 50) / 100;
  st->cents = scaled - st->note * 100;
}
