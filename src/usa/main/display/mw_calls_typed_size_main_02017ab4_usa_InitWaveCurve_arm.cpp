/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPitchDetector main_02017ab4_usa_InitWaveCurve
#define MATH_MakeFFTSinTable target_020a63b4
#define FX_SinCosTable_ target_020ba9c0
#define ResetPitchDetector target_02017b60
#define MI_CpuFill8 target_0209561c
/* NAMES END */

/* CMic's pitch detector (CMic + 0x30; the layout is DetectPitch's
 * PitchState). */
struct PitchDetector {
  char fftSinTable[0x184];   /* 0x000 MATH_MakeFFTSinTable for 256 points */
  int window[256];           /* 0x184 */
  int fft[256][2];           /* 0x584 */
  char pad[0xf90 - 0xd84];   /* 0xD84 magnitudes and results (DetectPitch) */
  int peak;                  /* 0xF90 */
  int unused[2];
  int magThreshold;          /* 0xF9C */
  int ampThreshold;          /* 0xFA0 */
};
struct Trig {
  short sine, cosine;
};
extern "C" {
extern Trig FX_SinCosTable_[];
void MATH_MakeFFTSinTable(PitchDetector *, int log2Points);
void MI_CpuFill8(void *, int, int);
void ResetPitchDetector(PitchDetector *);
}

#define FFT_LOG2_POINTS 8          /* 256-point FFT */
#define FFT_POINTS 256
/* The Hamming window 0.54 - 0.46 cos(2 pi i / 256), in 20.12. */
#define WINDOW_OFFSET 2212         /* 0.54 */
#define WINDOW_SCALE 1884          /* 0.46 */
/* Default thresholds: a spectrum peak must reach magThreshold and a
 * sample ampThreshold (DetectPitch). */
#define DEFAULT_MAG_THRESHOLD 7373
#define DEFAULT_AMP_THRESHOLD 5376

/* Sets up a pitch detector: the thresholds, the FFT sine table, a Hamming
 * window over 256 samples, a zeroed FFT buffer and the results
 * (ResetPitchDetector). Returns the detector. */
extern "C" PitchDetector *InitPitchDetector(PitchDetector *detector) {
  detector->peak = 0;
  detector->magThreshold = DEFAULT_MAG_THRESHOLD;
  detector->ampThreshold = DEFAULT_AMP_THRESHOLD;
  MATH_MakeFFTSinTable(detector, FFT_LOG2_POINTS);
  for (int i = 0; i < FFT_POINTS; ++i) {
    /* FX_SinCosTable_ has 4096 entries for a full turn. */
    int angle = ((i << 16) / FFT_POINTS) >> 4;
    detector->window[i] =
        (-FX_SinCosTable_[angle].cosine * WINDOW_SCALE) / 4096 + WINDOW_OFFSET;
  }
  MI_CpuFill8(detector->fft, 0, sizeof(detector->fft));
  ResetPitchDetector(detector);
  return detector;
}
