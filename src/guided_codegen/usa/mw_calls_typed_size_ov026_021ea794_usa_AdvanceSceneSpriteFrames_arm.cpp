#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec994[], target_021ec940[], target_021ec910[],
    target_021ec9dc[], target_021eca0c[];
int target_021e428c();
extern FrameStep target_021ecabc[];
}
extern "C" void ov026_021ea794_usa_AdvanceSceneSpriteFrames(u8 *scene,
                                                            int time) {
  if (!target_021e428c()) {
    target_021ec000(scene, 7);
    if ((time >> 12) > 30) {
      for (int i = 0; i < *(int *)(scene + 0x411f4); i++)
        target_0200aa6c(
            ((SceneSprite *)(scene + 0x42a34))[i].animation,
            (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
    }
    return;
  }
  target_021ec804(scene);
  int frame = time >> 12;
  target_021ec000(scene, target_021ebc74(scene, frame, target_021ecabc, 5, 3));
  if (frame <= 15)
    return;
  target_0200aa6c(
      ((SceneSprite *)(scene + 0x42a34))[*(int *)(scene + 0x411f4)].animation,
      (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 4));
  target_0200aa6c(scene + 0x430bc, target_021ec994[*(int *)(scene + 0x43e54)]);
  target_0200aa6c(scene + 0x4350c, target_021ec940[*(int *)(scene + 0x43e54)]);
  target_0200aa6c(scene + 0x4367c, target_021ec910[*(int *)(scene + 0x43e54)]);
  for (int i = 0; i < 2; ++i)
    target_0200aa6c(((SceneSprite *)(scene + 0x43724))[i].animation,
                    (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 5));
}
