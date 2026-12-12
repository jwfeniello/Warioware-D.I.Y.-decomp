/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTimeline_021e95f0 ov026_021e95f0_usa_UpdateSceneTimeline
#define SetSceneSpriteFromTransferValue target_021ec804
#define SelectTimedEntry target_021ebc74
#define SetSceneBackground target_021ec000
#define SetAnimationIfChanged target_0200aa6c
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021eca6c[];
extern short target_021ec9dc[];
}
extern "C" void UpdateSceneTimeline_021e95f0(u8 *scene, int time) {
  SetSceneSpriteFromTransferValue(scene);
  int frame = time >> 12;
  int image = SelectTimedEntry(scene, frame, target_021eca6c, 5, 4);
  SetSceneBackground(scene, image);
  if (frame > 30)
    for (int i = 0; i < *(int *)(scene + 0x411f4); ++i)
      SetAnimationIfChanged(((SceneSprite *)(scene + 0x42a34))[i].animation,
                      (short)(1 + target_021ec9dc[*(int *)(scene + 0x43e54)]));
}
