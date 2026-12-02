
typedef unsigned char u8;
extern "C" {
extern unsigned short *target_021a2c6c;
extern u8 target_021a0ae4[], target_021a0b34[];
void target_020118bc(u8 *, int, int, int), target_0200ea20(u8 *, int),
    target_0200aa2c(u8 *, short), target_02010eb0(u8 *, u8 *),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_02005b84(u8 *, int);
}
extern "C" void ov025_021ee718_usa_SetUpSceneDigits(u8 *scene) {
  unsigned short number = target_021a2c6c ? *target_021a2c6c : 0;
  for (int i = 0; i < 3; i++) {
    target_020118bc(scene + 0x43e9c + i * 0x170, *(int *)(scene + 0x422f4),
                    *(int *)(scene + 0x422f8), 0);
    *(short *)(scene + 0x44008 + i * 0x170) = 24;
    *(short *)(scene + 0x43eb0 + i * 0x170) = 512 + (14 + 8 * i);
    *(short *)(scene + 0x43eb2 + i * 0x170) = 92;
    target_0200ea20(scene + 0x43e9c + i * 0x170, 1);
  }
  target_0200aa2c(scene + 0x43f64, (short)(22 + number / 100 % 10));
  target_0200aa2c(scene + 0x440d4, (short)(22 + number / 10 % 10));
  target_0200aa2c(scene + 0x44244, (short)(22 + number / 1 % 10));
  for (int i = 0; i < 3; i++)
    target_02010eb0(scene + 0x2704, scene + 0x43e9c + i * 0x170);
  target_0200906c(target_021a0ae4, 0, 0, 64, 24, scene + 0x42894, 0, 0);
  target_0200906c(target_021a0b34, 0, 0, 64, 24, scene + 0x428a8, 0, 0);
  target_02005b84(scene + 0x411c8, 0x1f3);
}
