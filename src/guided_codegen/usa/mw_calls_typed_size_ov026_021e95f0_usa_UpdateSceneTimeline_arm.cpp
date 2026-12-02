#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021eca6c[];
extern short target_021ec9dc[];
}
extern "C" void ov026_021e95f0_usa_UpdateSceneTimeline(u8 *scene, int time) {
  target_021ec804(scene);
  int frame = time >> 12;
  int image = target_021ebc74(scene, frame, target_021eca6c, 5, 4);
  target_021ec000(scene, image);
  if (frame > 30)
    for (int i = 0; i < *(int *)(scene + 0x411f4); ++i)
      target_0200aa6c(((SceneSprite *)(scene + 0x42a34))[i].animation,
                      (short)(1 + target_021ec9dc[*(int *)(scene + 0x43e54)]));
}
