#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021eca54[];
extern short target_021ec9ac[];
extern int target_020c0b70;
}
extern "C" void ov026_021ea968_usa_UpdateSceneTimeline(u8 *scene, int time) {
  target_021ec804(scene);
  int frame = time >> 12;
  int image = target_021ebc74(scene, frame, target_021eca54, 3, 2);
  target_021ec000(scene, image);
  if (*(int *)(scene + 0x43e60) == 0 && frame >= 15)
    target_021ec6f0(scene, target_021ec9ac[*(int *)(scene + 0x43e54)]);
  if (*(int *)(scene + 0x43e60) == 1 && frame >= 105 - 2880 / target_020c0b70)
    target_021ec780(scene);
}
