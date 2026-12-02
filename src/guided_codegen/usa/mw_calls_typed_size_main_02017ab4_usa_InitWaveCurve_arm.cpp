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
void target_020a63b4(Wave *, int);
void target_0209561c(void *, int, int);
void target_02017b60(Wave *);
}

extern "C" Wave *main_02017ab4_usa_InitWaveCurve(Wave *w) {
  w->state = 0;
  w->scale = 7373;
  w->offset = 5376;
  target_020a63b4(w, 8);
  for (int i = 0; i < 256; ++i) {
    int angle = ((i << 16) / 256) >> 4;
    w->curve[i] = (-target_020ba9c0[angle].cosine * 1884) / 4096 + 2212;
  }
  target_0209561c(w->buffer, 0, 2048);
  target_02017b60(w);
  return w;
}
