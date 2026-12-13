/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DetectPitch main_02017ba8_usa_DetectPitch
#define ResetPitchDetector target_02017b60
#define MATH_FFT target_020a6680
#define FX_Sqrt target_0208f6f8
#define gMidiNoteFrequencies target_020b757c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef long long s64;

/* CMic's pitch detector (CMic + 0x30), set up by InitWaveCurve. */
struct PitchDetector {
  u8 fftSinTable[0x184];   // 0x000 MATH_MakeFFTSinTable for 256 points
  int window[256];         // 0x184 Hamming window, 20.12
  int fft[256][2];         // 0x584 {re, im} pairs
  int magnitude[128];      // 0xd84 of the first 128 bins
  int frequency;           // 0xf84 Hz
  int note;                // 0xf88 MIDI note number (69 = A4, 440 Hz)
  int cents;               // 0xf8c from the note, -50..49
  int peak;                // 0xf90 largest |sample|
  int bin;                 // 0xf94 the strongest bin above magThreshold
  int centroid;            // 0xf98 bin centre of mass around `bin`, 20.12
  int magThreshold;        // 0xf9c
  int ampThreshold;        // 0xfa0
};

/* ResetPitchDetector takes only the detector; the samples are passed as
 * in the retail call (r1 still holds them). */
extern "C" void ResetPitchDetector(PitchDetector *, short *);
/* MATH_FFT(data, log2 of the points, sine table). */
extern "C" void MATH_FFT(int (*)[2], int, PitchDetector *);
extern "C" int FX_Sqrt(int);
/* The frequency in Hz of each MIDI note 0-127, rounded (8, 8, 9, ...). */
extern "C" u16 gMidiNoteFrequencies[];

#define PITCH_SAMPLES 256
#define PITCH_BINS 128
/* Sound must start within the first quarter and last into the last
 * quarter of the 256 samples. */
#define PITCH_LATEST_START 0x40
#define PITCH_EARLIEST_END 0xc0
#define FIRST_BIN 3
#define LAST_BIN 0x7d
#define MIDI_NOTES 0x7f
/* Hz of one bin: (bin << 12) * 4000 >> 20 = bin * 15.625, so the samples
 * are probably taken at 4 kHz. */
#define SAMPLE_RATE_HZ 4000

/* Finds the pitch of 256 samples: needs sound (|sample| above
 * ampThreshold) starting in the first quarter and lasting into the last;
 * then normalises the samples by the peak, applies the window, runs a
 * 256-point FFT and takes the magnitudes of bins 1-127. Skipping the
 * low bins that are already above half of magThreshold, the peak bin is
 * the strongest one of the first run of bins at or above magThreshold.
 * Its centre of mass over bins peak-2..peak+2 gives the frequency, which
 * the MIDI note table turns into `note` and `cents`. When any test fails
 * the results stay as ResetPitchDetector left them (note 0). */
extern "C" void DetectPitch(PitchDetector *st, short *samples) {
  int i;
  int v;
  int first = -1;
  int last = -1;
  ResetPitchDetector(st, samples);
  st->peak = 0;
  for (i = 0; i < PITCH_SAMPLES; i++) {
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
  if (first > PITCH_LATEST_START)
    return;
  if (last < PITCH_EARLIEST_END)
    return;
  if (st->peak <= st->ampThreshold)
    return;
  for (int k = 0; k < PITCH_SAMPLES; k++) {
    int i2 = k * 2;
    (&st->fft[0][0])[i2] = (samples[k] * st->window[k]) / st->peak;
    (&st->fft[0][0])[i2 + 1] = 0;
  }
  MATH_FFT(st->fft, 8, st);
  st->magnitude[0] = 0;
  for (i = 1; i < PITCH_BINS; i++) {
    int re = st->fft[i][0], im = st->fft[i][1];
    st->magnitude[i] = FX_Sqrt(re * re + im * im);
  }
  int j;
  for (j = FIRST_BIN; j <= LAST_BIN; j++) {
    if (st->magnitude[j] < st->magThreshold / 2)
      break;
  }
  st->bin = 0;
  for (; j <= LAST_BIN; j++) {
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
  st->frequency = (int)(((s64)c * SAMPLE_RATE_HZ + 0x80000) / 0x100000);
  int n;
  const u16 *tbl = gMidiNoteFrequencies;
  for (n = 1; n < MIDI_NOTES; n++) {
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
