
typedef unsigned char u8;
extern "C" {
int target_0200c51c(int, int, int, int, int),
    target_0200c558(int, int, int, int, int);
void target_0200ea20(u8 *, int), target_021ef748(u8 *, int),
    target_021ef100(u8 *, int), target_021ef200(u8 *, int),
    target_021ef180(u8 *, int), target_021ef2e0(u8 *, int);
}
extern "C" void ov024_021ee408_usa_UpdateSceneSpritePositions(u8 *scene,
                                                              int time) {
  int frame = time >> 12;
  if (frame > 200)
    *(short *)(scene + 0x4447e) = target_0200c51c(frame, 200, 230, 96, 288);
  else if (frame >= 90 && frame <= 120) {
    *(short *)(scene + 0x4447e) = target_0200c558(frame, 90, 120, 288, 96);
    target_0200ea20(scene + 0x44468, 1);
  }
  if (frame > 35) {
    *(int *)(scene + 0x44754) =
        target_0200c51c(frame, 36, 60, 110 << 12, 480 << 12);
    target_021ef748(scene, *(int *)(scene + 0x44754) >> 12);
    if (*(int *)(scene + 0x44754) > (480 << 12))
      for (int i = 0; i < 2; i++)
        target_0200ea20(scene + 0x43328 + i * 0x170, 0);
  } else if (frame > 10) {
    *(int *)(scene + 0x44754) = 110 << 12;
    target_021ef748(scene, *(int *)(scene + 0x44754) >> 12);
  }
  target_021ef100(scene, -1);
  target_021ef200(scene, 0);
  target_021ef180(scene, -1);
  target_021ef2e0(scene, 0);
}
