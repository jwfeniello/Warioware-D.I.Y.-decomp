#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec988[], target_021ec91c[], target_021ec970[],
    target_021ec9dc[], target_021eca0c[];
int target_021e428c();
extern FrameStep target_021eca94[];
}
extern "C" void ov026_021ea5a4_usa_AdvanceSceneSpriteFrames(u8 *scene,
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
  target_021ec000(scene, target_021ebc74(scene, frame, target_021eca94, 5, 1));
  if (frame <= 15)
    return;
  for (int i = 0; i < *(int *)(scene + 0x411f4); i++)
    target_0200aa6c(((SceneSprite *)(scene + 0x42a34))[i].animation,
                    (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
  target_0200aa6c(scene + 0x430bc, target_021ec988[*(int *)(scene + 0x43e54)]);
  target_0200aa6c(scene + 0x4350c, target_021ec91c[*(int *)(scene + 0x43e54)]);
  target_0200aa6c(scene + 0x4367c, target_021ec970[*(int *)(scene + 0x43e54)]);
  for (int i = 0; i < 2; ++i)
    target_0200aa6c(((SceneSprite *)(scene + 0x43724))[i].animation,
                    (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 4));
}
