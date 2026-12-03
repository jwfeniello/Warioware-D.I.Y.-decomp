typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
extern void *target_021ed2e0[], *target_021ed2c8[];
extern const short target_021ec928[];
void target_0200ea20(void *, int), target_0200aa2c(void *, int),
    target_021eb9d0(void *), target_02008a28(int, void *, int, int),
    target_02008fac(void *, int, void *);
}
struct Position {
  short x, y;
};
static inline void setPosition(Position *p, short x, short y) {
  p->x = x;
  p->y = y;
}

extern "C" void ov026_021ebcac_usa_ShowSceneActorsAndBackgrounds(u8 *scene) {
  int offset;
  int i;

  (*(int *)(target_020c94f4 + 0x194)) = 1;
  target_0200ea20(scene + 0x42FF4, 1);
  i = 0;
  do {
    offset = i * 0x170;
    target_0200ea20(scene + 0x43444 + offset, 1);
    target_0200ea20(scene + 0x43724 + offset, 1);
    i += 1;
  } while (i < 2);
  target_0200ea20(scene + 0x43164, 1);
  if ((*(int *)(scene + 0x43E58)) != -1) {
    target_0200ea20(scene + 0x43B74, 1);
  }
  if ((*(u8 *)(scene + 0x43E65)) != 0) {
    target_0200ea20(scene + 0x425E4, 1);
    target_0200ea20(scene + 0x42754, 0);
    target_0200ea20(scene + 0x428C4, 0);
    short y = (short)target_021ec928[(*(int *)(scene + 0x43E54))];
    *(short *)(scene + 0x425f8) = 128;
    *(short *)(scene + 0x425fa) = y;
    target_0200aa2c(scene + 0x426AC, 0x1E);
  } else {
    target_021eb9d0(scene);
  }
  target_02008a28(0x16, target_021ed2e0[(*(int *)(scene + 0x43E54))], 0, 1);
  target_02008fac(target_021a0af8, 0, scene + 0x4258C);
  target_02008a28(0x26, target_021ed2c8[(*(int *)(scene + 0x43E54))], 0, 1);
  target_02008fac(target_021a0b48, 0, scene + 0x425A0);
}
