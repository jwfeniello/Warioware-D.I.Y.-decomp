#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec97c[], target_021ec94c[], target_021eca18[],
    target_021ec9dc[], target_021eca0c[];
extern int target_021a2c44;
extern FrameStep target_021ecbac[];
}
extern "C" int ov026_021e8ecc_usa_FinishSceneTimeline(u8 *scene, int time) {
  if (scene[0x43e64])
    return 1;
  int frame = time >> 12;
  target_021ec000(scene,
                  target_021ebc74(scene, frame, target_021ecbac, 15, 12));
  if (frame > 120) {
    target_0200aa6c(scene + 0x430bc,
                    target_021ec97c[*(int *)(scene + 0x43e54)]);
    for (int i = 0; i < target_021a2c44; i++)
      target_0200aa6c(((SceneSprite *)(scene + 0x42a34))[i].animation,
                      (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
    if (*(int *)(scene + 0x43e58) != -1)
      target_0200ea20(scene + 0x43b74, 1);
    for (int i = 0; i < 2; ++i)
      target_0200aa6c(((SceneSprite *)(scene + 0x43724))[i].animation,
                      (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 1));
    target_0200aa6c(scene + 0x4350c,
                    target_021ec94c[*(int *)(scene + 0x43e54)]);
    target_0200aa6c(scene + 0x4367c,
                    target_021eca18[*(int *)(scene + 0x43e54)]);
  }
  return frame >= 240;
}
