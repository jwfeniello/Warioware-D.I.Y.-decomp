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
    target_0200d75c(void *, unsigned short, int, int, int, int);
int target_020b3f68(int, int);
}

extern "C" void ov023_021eb554_usa_StartStageWaveTrack(u8 *s) {
  target_02005b84(s + 0x411c8, 489);
  for (int i = 0; i < target_021a2c44; i++)
    if (i < *(int *)(s + 0x411f4))
      target_0200aa2c(((Widget *)(s + 0x43794))[i].image, 11);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  target_0200aa2c(s + 0x44f5c, 10);
  target_0200ea20(s + 0x44e94, 1);
  *(short *)(s + 279336) = 0;
  *(short *)(s + 279338) = 0;
  *(short *)(s + 279372) = 0;
  *(short *)(s + 279374) = 0;
  target_0200ea20(s + 0x44314, 0);
  target_0200d814(s + 0x44338);
  target_0200aa2c(s + 0x443dc, 25);
  *(short *)(s + 0x43d68) = 0;
  *(short *)(s + 0x43d6a) = 0;
  target_0200ea20(s + 0x43d54, 1);
  target_0200d814(s + 0x43d78);
  target_0200d75c(s + 0x43d78, target_020b3f68(0, target_020c0b70), 2, 384, 97,
                  4);
  target_0200d75c(s + 0x43d78, target_020b3f68(3840, target_020c0b70), 2, 384,
                  97, 4);
  target_0200d75c(s + 0x43d78, target_020b3f68(12960, target_020c0b70), 2, 128,
                  97, 2);
  target_0200d75c(s + 0x43d78, target_020b3f68(24000, target_020c0b70), 2, 128,
                  97, 2);
  target_0200d75c(s + 0x43d78, target_020b3f68(27600, target_020c0b70), 2, -128,
                  97, 2);
  s[0x43d80] &= ~2;
}
