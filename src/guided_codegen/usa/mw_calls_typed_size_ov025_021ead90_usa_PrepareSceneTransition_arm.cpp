
typedef unsigned char u8;
struct Display {
  u8 p[16];
  unsigned primary;
  u8 p2[0xa8];
  int scroll1;
  u8 p3[0x78];
  unsigned secondary;
  u8 p4[0xa8];
  int scroll2;
};
struct Resources {
  int ids[64];
};
extern "C" {
extern Resources target_021efd88;
extern Display target_020c94f4;
extern u8 target_021a0a6c[], target_021f0b30[], target_021f0bac[],
    target_021a0af8[], target_021a0b48[];
int target_02007eb0(int);
void target_02007b0c(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
}
extern "C" void ov025_021ead90_usa_PrepareSceneTransition(u8 *scene) {
  target_020c94f4.primary |= 4;
  target_020c94f4.secondary |= 4;
  target_020c94f4.scroll1 = 0;
  target_020c94f4.scroll2 = 0;
  target_02007b0c(target_021a0a6c + 12 * target_02007eb0(20), target_021f0b30,
                  0);
  target_02007b0c(target_021a0a6c + 12 * target_02007eb0(36), target_021f0bac,
                  0);
  target_02008a28(22, target_021efd88.ids[40], 0, 1);
  if (scene[0x44fe0])
    target_02008fac(target_021a0af8, 0, scene + 0x4259c);
  else
    target_02008fac(target_021a0af8, 0, scene + 0x4240c);
  target_02008a28(38, target_021efd88.ids[60], 0, 1);
  if (scene[0x44fe0])
    target_02008fac(target_021a0b48, 0, scene + 0x42664);
  else
    target_02008fac(target_021a0b48, 0, scene + 0x424d4);
  for (int i = 0; i < 3; i++)
    target_0200ea20(scene + 0x4290c + i * 0x170, 0);
  target_0200ea20(scene + 0x42d5c, 0);
  target_0200ea20(scene + 0x43a4c, 0);
  target_0200ea20(scene + 0x43bbc, 0);
  target_0200ea20(scene + 0x42ecc, 0);
  target_0200ea20(scene + 0x4303c, 0);
  target_0200ea20(scene + 0x431ac, 0);
  target_0200ea20(scene + 0x4331c, 0);
  target_0200ea20(scene + 0x4348c, 0);
  target_0200ea20(scene + 0x435fc, 0);
  scene[0x44fe1] = 0;
  scene[0x44fed] = 0;
}
