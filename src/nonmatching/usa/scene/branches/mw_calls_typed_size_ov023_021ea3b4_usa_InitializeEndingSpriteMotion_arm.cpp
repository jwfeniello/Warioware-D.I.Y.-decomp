typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Motion {
  int x, y, vx, vy;
};
extern "C" {
extern u8 target_021ee1d4[], target_021ee708[], target_021ee920[],
    target_021ee5e8[], target_020c94f4[];
extern short target_020ba9c0[];
extern int target_021a2c44, target_020c0b70, target_021ee0a4[],
    target_021ee08c[], target_021ee098[];
int target_0200c4b8(int, int, int, int, int), target_020b3f68(int, int);
void target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_0200ea20(u8 *, int),
    target_0200aa6c(u8 *, int), target_0200aa2c(u8 *, int);
}
struct EndingMotionScene {
  u8 prefix[0x45020];
  Motion tracks[3];
};

extern "C" void ov023_021ea3b4_usa_InitializeEndingSpriteMotion(u8 *s) {
  for (int i = 0; i < 3; ++i)
    target_0200ea20(s + 0x43344 + i * 368, 1);
  for (int i = 0; i < 4; ++i) {
    u8 *widget = s + 0x43794 + i * 368;
    target_0200ea20(widget, i < target_021a2c44);
    if (i < *(int *)(s + 0x411f4))
      target_0200aa2c(widget + 200, 12);
  }
  for (int i = 0; i < 3; ++i) {
    int px = target_021ee0a4[i] + 304, py = target_021ee08c[i];
    *(int *)(s + i * 16 + 282656) = px << 12;
    *(int *)(s + i * 16 + 282660) = py << 12;
    int speed =
        target_020b3f68((target_021ee098[i] * target_020c0b70) << 12, 120);
    *(int *)(s + i * 16 + 282664) = speed;
    *(int *)(s + i * 16 + 282668) = -speed / 4;
  }
  for (int i = 0; i < 3; ++i) {
    u8 *widget = s + 0x448d4 + i * 368;
    int x = *(int *)(s + i * 16 + 282656), y = *(int *)(s + i * 16 + 282660);
    *(short *)(widget + 20) = x >> 12;
    *(short *)(widget + 22) = y >> 12;
    target_0200ea20(widget, 1);
  }
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  target_0200aa2c(s + 0x44f5c, 10);
  target_0200ea20(s + 0x44e94, 1);
  target_021ed7c4(s, 0, target_021ee920, 19);
  target_021ed69c(s, 0, target_021ee5e8, 12);
  *(int *)(target_020c94f4 + 104) = 1;
  *(int *)(target_020c94f4 + 108) = 1;
  *(int *)(target_020c94f4 + 400) = 1;
  *(int *)(target_020c94f4 + 404) = 1;
  s[0x46068] = 0;
}