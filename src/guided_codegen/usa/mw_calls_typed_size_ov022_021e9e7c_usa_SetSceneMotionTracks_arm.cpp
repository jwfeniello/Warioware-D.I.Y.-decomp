#include "src/guided_codegen/usa/scene_motion_tracks.h"
struct Sprite {
  u8 pad[20];
  short x, y;
  u8 pad2[0xb0];
  u8 animation[0xa8];
};
extern "C" {
extern int target_021a2c44;
void target_0200aa2c(u8 *, int);
}
extern "C" void ov022_021e9e7c_usa_SetSceneMotionTracks(u8 *scene) {
  for (int i = 0; i < 4; ++i) {
    target_0200ea20(scene + 0x43184 + i * 368, (i < target_021a2c44));
  }
  target_0200aa2c(
      ((Sprite *)(scene + 0x43184))[*(int *)(scene + 0x411f4)].animation, 0);
  int index = *(int *)(scene + 0x411f4);
  ((Sprite *)(scene + 0x43184))[index].x = index * 43 + 64;
  ((Sprite *)(scene + 0x43184))[index].y = 120;
  *(short *)(scene + 0x43d18) = 0;
  *(short *)(scene + 0x43d1a) = 0;
  target_0200d814(scene + 0x43d28);
  target_0200d75c(scene + 0x43d28,
                  (unsigned short)(target_020b3f68(0, target_020c0b70)), 17,
                  -128, -64, 0);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(1680), 17, -128, -64, 0);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(1800), 17, 128, 52, 4);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(2400), 17, 128, -64, 4);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(5400), 17, 128, -64, 2);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(6240), 17, 128, 56, 2);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(7080), 17, 128, 56, 2);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(7200), 17, 128, 52, 2);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(10800), 17, 128, 52, 0);
  target_0200d75c(scene + 0x43d28, SCENE_MOTION_TIME(14400), 17, -128, -64, 0);
  scene[0x43d30] = (scene[0x43d30] & ~2);
  target_0200ea20(scene + 0x43d04, 1);
  *(short *)(scene + 0x43e88) = 0;
  *(short *)(scene + 0x43e8a) = 0;
  target_0200d814(scene + 0x43e98);
  target_0200d75c(scene + 0x43e98,
                  (unsigned short)(target_020b3f68(0, target_020c0b70)), 2, 360,
                  80, 1);
  target_0200d75c(scene + 0x43e98, SCENE_MOTION_TIME(1800), 2, 128, 80, 1);
  target_0200d75c(scene + 0x43e98, SCENE_MOTION_TIME(10920), 2, 128, 80, 1);
  target_0200d75c(scene + 0x43e98, SCENE_MOTION_TIME(12600), 2, -104, 80, 1);
  scene[0x43ea0] = (scene[0x43ea0] & ~2);
  target_0200ea20(scene + 0x43e74, 1);
}
