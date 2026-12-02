
typedef unsigned char u8;
extern "C" {
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, short),
    target_021ef748(u8 *, int), target_02005b84(u8 *, int);
}
extern "C" void ov024_021ee330_usa_InitializeSceneSpritePositions(u8 *scene) {
  target_0200ea20(scene + 0x2704, 1);
  target_0200ea20(scene + 0x431b8, 0);
  target_0200aa2c(scene + 0x433f0, 8);
  target_0200aa2c(scene + 0x43560, 8);
  target_0200ea20(scene + 0x43328, 1);
  target_0200ea20(scene + 0x43498, 1);
  *(int *)(scene + 0x44754) = 114 << 12;
  target_021ef748(scene, *(int *)(scene + 0x44754) >> 12);
  target_0200aa2c(scene + 0x44530, 15);
  *(short *)(scene + 0x4447c) = 128;
  *(short *)(scene + 0x4447e) = 288;
  target_0200ea20(scene + 0x44468, 0);
  target_02005b84(scene + 0x411c8, 0x1fe);
}
