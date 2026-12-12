/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWaveCurve main_02017ab4_usa_InitWaveCurve
#define MATH_MakeFFTSinTable target_020a63b4
#define MemFill32_0209561c target_0209561c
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
extern Trig target_020ba9c0[];
void MATH_MakeFFTSinTable(Wave *, int);
void MemFill32_0209561c(void *, int, int);
void ResetPitchDetector(Wave *);
}

extern "C" Wave *InitWaveCurve(Wave *w) {
  w->state = 0;
  w->scale = 7373;
  w->offset = 5376;
  MATH_MakeFFTSinTable(w, 8);
  for (int i = 0; i < 256; ++i) {
    int angle = ((i << 16) / 256) >> 4;
    w->curve[i] = (-target_020ba9c0[angle].cosine * 1884) / 4096 + 2212;
  }
  MemFill32_0209561c(w->buffer, 0, 2048);
  ResetPitchDetector(w);
  return w;
}
