/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSceneSpriteFrames_021ea794 ov026_021ea794_usa_AdvanceSceneSpriteFrames
#define SetAnimationIfChanged target_0200aa6c
#define IsSceneVariantSoundEnabled target_021e428c
#define SetSceneBackground target_021ec000
#define SetSceneSpriteFromTransferValue target_021ec804
#define SelectTimedEntry target_021ebc74
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec994[], target_021ec940[], target_021ec910[],
    target_021ec9dc[], target_021eca0c[];
int IsSceneVariantSoundEnabled();
extern FrameStep target_021ecabc[];
}
extern "C" void AdvanceSceneSpriteFrames_021ea794(u8 *scene,
                                                            int time) {
  if (!IsSceneVariantSoundEnabled()) {
    SetSceneBackground(scene, 7);
    if ((time >> 12) > 30) {
      for (int i = 0; i < *(int *)(scene + 0x411f4); i++)
        SetAnimationIfChanged(
            ((SceneSprite *)(scene + 0x42a34))[i].animation,
            (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
    }
    return;
  }
  SetSceneSpriteFromTransferValue(scene);
  int frame = time >> 12;
  SetSceneBackground(scene, SelectTimedEntry(scene, frame, target_021ecabc, 5, 3));
  if (frame <= 15)
    return;
  SetAnimationIfChanged(
      ((SceneSprite *)(scene + 0x42a34))[*(int *)(scene + 0x411f4)].animation,
      (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 4));
  SetAnimationIfChanged(scene + 0x430bc, target_021ec994[*(int *)(scene + 0x43e54)]);
  SetAnimationIfChanged(scene + 0x4350c, target_021ec940[*(int *)(scene + 0x43e54)]);
  SetAnimationIfChanged(scene + 0x4367c, target_021ec910[*(int *)(scene + 0x43e54)]);
  for (int i = 0; i < 2; ++i)
    SetAnimationIfChanged(((SceneSprite *)(scene + 0x43724))[i].animation,
                    (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 5));
}
