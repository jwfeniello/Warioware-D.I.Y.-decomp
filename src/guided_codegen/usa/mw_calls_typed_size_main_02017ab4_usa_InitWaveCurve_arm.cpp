/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWaveCurve main_02017ab4_usa_InitWaveCurve
#define FX_SinCosTable_ target_020ba9c0
#define MATH_MakeFFTSinTable target_020a63b4
#define MI_CpuFill8 target_0209561c
#define ResetPitchDetector target_02017b60
/* NAMES END */
struct Wave {
  char pad[388];
  int curve[256];
  int buffer[512];
  char gap[524];
  int state, unused[2], scale, offset;
};
struct Trig {
  short sine, cosine;
};
extern "C" {
extern Trig FX_SinCosTable_[];
void MATH_MakeFFTSinTable(Wave *, int);
void MI_CpuFill8(void *, int, int);
void ResetPitchDetector(Wave *);
}

extern "C" Wave *InitWaveCurve(Wave *w) {
  w->state = 0;
  w->scale = 7373;
  w->offset = 5376;
  MATH_MakeFFTSinTable(w, 8);
  for (int i = 0; i < 256; ++i) {
    int angle = ((i << 16) / 256) >> 4;
    w->curve[i] = (-FX_SinCosTable_[angle].cosine * 1884) / 4096 + 2212;
  }
  MI_CpuFill8(w->buffer, 0, 2048);
  ResetPitchDetector(w);
  return w;
}
