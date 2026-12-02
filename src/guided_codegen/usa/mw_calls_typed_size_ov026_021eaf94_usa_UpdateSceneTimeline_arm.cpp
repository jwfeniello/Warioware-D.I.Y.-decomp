#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021ecae4[];
extern short target_021ec9d0[];
extern int target_020c0b70;
}
extern "C" void ov026_021eaf94_usa_UpdateSceneTimeline(u8 *scene, int time) {
  target_021ec804(scene);
  int frame = time >> 12;
  if (scene[0x43e5c])
    return;
  int image = target_021ebc74(scene, frame, target_021ecae4, 6, 0);
  target_021ec000(scene, image);
  if (frame > 60)
    scene[0x43e5c] = 1;
  if (*(int *)(scene + 0x43e60) == 0 && frame >= 60)
    target_021ec6f0(scene, target_021ec9d0[*(int *)(scene + 0x43e54)]);
  if (*(int *)(scene + 0x43e60) == 1 && frame >= 240 - 2880 / target_020c0b70)
    target_021ec780(scene);
}
