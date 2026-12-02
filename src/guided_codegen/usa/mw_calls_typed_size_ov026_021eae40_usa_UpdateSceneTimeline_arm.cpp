#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021ecb14[];
extern short target_021ec9c4[];
extern int target_020c0b70;
}
extern "C" void ov026_021eae40_usa_UpdateSceneTimeline(u8 *scene, int time) {
  target_021ec804(scene);
  int frame = time >> 12;
  int image = target_021ebc74(scene, frame, target_021ecb14, 6, 5);
  target_021ec000(scene, image);
  if (*(int *)(scene + 0x43e60) == 0 && frame >= 30)
    target_021ec6f0(scene, target_021ec9c4[*(int *)(scene + 0x43e54)]);
  if (*(int *)(scene + 0x43e60) == 1 && frame >= 240 - 2880 / target_020c0b70)
    target_021ec780(scene);
}
