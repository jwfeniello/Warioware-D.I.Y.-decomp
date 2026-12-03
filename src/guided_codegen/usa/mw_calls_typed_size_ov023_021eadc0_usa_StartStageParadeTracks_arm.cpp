typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
struct Motion {
  int x, y, dx, dy;
};
extern "C" {
extern int target_021a2c44, target_020c0b70;
extern u8 target_020c94f4[], target_021ee920[], target_021ee5e8[];
void target_0200ea20(void *, int), target_0200aa2c(void *, short),
    target_0200aa6c(void *, int), target_021e920c(Widget *, short, short),
    target_02005bb0(u8 *, int), target_02005b84(u8 *, int),
    target_021e41c4(u8 *), target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_02005ba4(u8 *, int),
    target_021e42ec(u8 *, u8 *);
}
extern "C" {
extern int target_021ee0a4[], target_021ee08c[], target_021ee098[];
}
extern "C" {
extern u8 target_021ee330[], target_021ee3b4[];
void target_0200d814(void *),
    target_0200d75c(void *, unsigned short, short, short, short, int);
int target_020b3f68(int, int);
}

extern "C" void ov023_021eadc0_usa_StartStageParadeTracks(u8 *s) {
  target_02005b84(s + 0x411c8, 488);
  for (int i = 0; i < target_021a2c44; i++)
    if (i < *(int *)(s + 0x411f4))
      target_0200aa2c(((Widget *)(s + 0x43794))[i].image, 11);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  target_0200aa2c(s + 0x44f5c, 10);
  target_0200ea20(s + 0x44e94, 1);
  (*(short *)(s + 0x44328)) = 0;
  (*(short *)(s + 0x4432A)) = 0;
  target_0200ea20(s + 0x44314, 1);
  target_0200d814(s + 0x44338);
  target_0200d75c((s + 0x44338), target_020b3f68(0, target_020c0b70), -1, 0x130,
                  0x83, 1);
  target_0200d75c((s + 0x44338), target_020b3f68(0x78, target_020c0b70), 7,
                  0x130, 0x83, 1);
  target_0200d75c((s + 0x44338), target_020b3f68(0x3840, target_020c0b70), 7,
                  -0xB4, 0x83, 1);
  s[0x44340] &= ~2;
  (*(short *)(s + 0x44498)) = 0;
  (*(short *)(s + 0x4449A)) = 0;
  target_0200ea20(s + 0x44484, 1);
  target_0200d814(s + 0x444A8);
  target_0200d75c((s + 0x444A8), target_020b3f68(0, target_020c0b70), -1, 0x1B4,
                  0x8B, 1);
  target_0200d75c((s + 0x444A8), target_020b3f68(0x1E0, target_020c0b70), 7,
                  0x1B4, 0x8B, 1);
  target_0200d75c((s + 0x444A8), target_020b3f68(0x3840, target_020c0b70), 7,
                  -0x30, 0x8B, 1);
  s[0x444B0] &= ~2;
  (*(short *)(s + 0x44608)) = 0;
  (*(short *)(s + 0x4460A)) = 0;
  target_0200ea20(s + 0x445F4, 1);
  target_0200d814(s + 0x44618);
  target_0200d75c((s + 0x44618), target_020b3f68(0, target_020c0b70), -1, 0x177,
                  0x95, 1);
  target_0200d75c((s + 0x44618), target_020b3f68(0xF0, target_020c0b70), 7,
                  0x177, 0x95, 1);
  target_0200d75c((s + 0x44618), target_020b3f68(0x3840, target_020c0b70), 7,
                  -0x6D, 0x95, 1);
  s[0x44620] &= ~2;
  (*(short *)(s + 0x43D68)) = 0;
  (*(short *)(s + 0x43D6A)) = 0;
  target_0200ea20(s + 0x43D54, 1);
  target_0200d814(s + 0x43D78);
  target_0200d75c((s + 0x43D78), target_020b3f68(0, target_020c0b70), 3, 0x180,
                  0x61, 4);
  target_0200d75c((s + 0x43D78), target_020b3f68(0x1C20, target_020c0b70), 3,
                  0x180, 0x61, 4);
  target_0200d75c((s + 0x43D78), target_020b3f68(0x32A0, target_020c0b70), 3,
                  0x80, 0x61, 2);
  target_0200d75c((s + 0x43D78), target_020b3f68(0x5DC0, target_020c0b70), 3,
                  0x80, 0x61, 2);
  target_0200d75c((s + 0x43D78), target_020b3f68(0x6BD0, target_020c0b70), 3,
                  -0x80, 0x61, 2);

  s[0x43D80] &= ~2;
  for (int i = 0; i < 3; i++) {
    u8 *row = s + i * 368;
    u8 *w = s + 0x43ec4 + i * 368;
    *(short *)(row + 0x43ed8) = 0;
    *(short *)(row + 0x43eda) = 0;
    target_0200ea20(w, 1);
    target_0200d814(w + 0x24);
    target_0200d75c(w + 0x24, target_020b3f68(0, target_020c0b70),
                    (short)(i + 4), 384, 97, 4);
    target_0200d75c(w + 0x24, target_020b3f68((i + 60) * 120, target_020c0b70),
                    (short)(i + 4), 384, 97, 4);
    target_0200d75c(w + 0x24, target_020b3f68((i + 108) * 120, target_020c0b70),
                    (short)(i + 4), 128, 97, 2);
    target_0200d75c(w + 0x24, target_020b3f68((i + 200) * 120, target_020c0b70),
                    (short)(i + 4), 128, 97, 2);
    target_0200d75c(w + 0x24, target_020b3f68((i + 230) * 120, target_020c0b70),
                    (short)(i + 4), -128, 97, 2);
    w[0x2c] &= ~2;
  }
  target_02005ba4(s + 0x46060, 295);
  target_021e42ec(s, s + 0x46060);
}
