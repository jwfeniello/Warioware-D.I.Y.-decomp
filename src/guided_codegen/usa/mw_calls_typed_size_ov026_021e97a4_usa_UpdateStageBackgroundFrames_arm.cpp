
typedef unsigned char u8;
extern "C" {
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x54];
  int priority;
  u8 p3[0xcc];
  unsigned secondary;
};
extern Display target_020c94f4;
void target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
void target_021ec804(u8 *);
extern int target_021ed4f4[][7], target_021ed59c[][9];
extern u8 target_021a0af8[], target_021a0b48[];
}
extern "C" void target_0200ea20(u8 *, int);

extern "C" void ov026_021e97a4_usa_UpdateStageBackgroundFrames(u8 *s,
                                                               int time) {
  target_021ec804(s);
  if (time < 0)
    return;
  int frame = (time >> 12) - 1;
  if (frame < 0)
    frame = 0;
  if (frame <= 6) {
    target_02008a28(22, target_021ed4f4[*(int *)(s + 0x43e54)][frame], 0, 1);
    target_02008fac(target_021a0af8, 0, s + 271156 + frame * 20);
  } else {
    target_020c94f4.primary &= ~4;
  }
  if (frame <= 8) {
    target_02008a28(38, target_021ed59c[*(int *)(s + 0x43e54)][frame], 0, 1);
    target_02008fac(target_021a0b48, 0, s + 271296 + frame * 20);
  } else {
    target_020c94f4.secondary &= ~4;
  }
  target_020c94f4.primary &= ~2;
  for (int i = 0; i < 3; ++i)
    target_0200ea20(s + 271844 + i * 368, 0);
  for (int i = 0; i < 4; ++i)
    target_0200ea20(s + 272948 + i * 368, 0);
  target_0200ea20(s + 0x42ff4, 0);
  target_0200ea20(s + 0x43164, 0);
  if (*(int *)(s + 0x43e58) != -1)
    target_0200ea20(s + 0x43b74, 0);
  for (int i = 0; i < 2; ++i)
    target_0200ea20(s + 275524 + i * 368, 0);
  for (int i = 0; i < 2; ++i)
    target_0200ea20(s + 276260 + i * 368, 0);
}
