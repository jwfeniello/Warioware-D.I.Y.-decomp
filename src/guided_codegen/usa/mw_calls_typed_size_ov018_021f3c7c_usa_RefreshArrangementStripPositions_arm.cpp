typedef unsigned char u8;
struct W {
  u8 pre[200], image[168];
};
extern "C" {
extern u8 *target_021a2c1c, target_0220b5dc[], target_0220b5de[];
int target_021f7928(u8 *), target_021f79a0(u8 *);
short target_021f44b0(u8 *, int);
void target_0200ea20(void *, int), target_021f4464(u8 *, int, short, short),
    target_0200aa2c(void *, short),
    target_0200f084(void *, short, short, int, int), target_021f75bc(u8 *, int);
int target_02039a64(u8 *, u8 *, void *, int);
}

extern "C" void ov018_021f3c7c_usa_RefreshArrangementStripPositions(u8 *s) {
  if (target_021f7928(s)) {
    target_0200ea20(s + 0xaecc, 0);
    target_0200ea20(s + 0xa834, 0);
    if (!target_021f79a0(s))
      target_0200ea20(s + 0x186d4, 0);
  } else {
    target_0200ea20(s + 0xaecc, 1);
    target_0200ea20(s + 0xa834, 1);
    if (!target_021f79a0(s))
      target_0200ea20(s + 0x186d4, 1);
  }
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    *(short *)(s + i * 368 + 0xe682) = target_021f44b0(s, i) - 20;
    short y = target_021f44b0(s, i);
    target_021f4464(s, i, *(short *)(target_0220b5dc + i * 64 + 0x642), y);
  }
}
