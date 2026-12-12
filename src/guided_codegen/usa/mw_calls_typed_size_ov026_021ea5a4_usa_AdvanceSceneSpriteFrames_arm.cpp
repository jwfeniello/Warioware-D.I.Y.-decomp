/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSceneSpriteFrames_021ea5a4 ov026_021ea5a4_usa_AdvanceSceneSpriteFrames
#define SetAnimationIfChanged target_0200aa6c
#define IsSceneVariantSoundEnabled target_021e428c
#define SetSceneBackground target_021ec000
#define SetSceneSpriteFromTransferValue target_021ec804
#define SelectTimedEntry target_021ebc74
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec988[], target_021ec91c[], target_021ec970[],
    target_021ec9dc[], target_021eca0c[];
int IsSceneVariantSoundEnabled();
extern FrameStep target_021eca94[];
}
extern "C" void AdvanceSceneSpriteFrames_021ea5a4(u8 *scene,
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
  SetSceneBackground(scene, SelectTimedEntry(scene, frame, target_021eca94, 5, 1));
  if (frame <= 15)
    return;
  for (int i = 0; i < *(int *)(scene + 0x411f4); i++)
    SetAnimationIfChanged(((SceneSprite *)(scene + 0x42a34))[i].animation,
                    (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
  SetAnimationIfChanged(scene + 0x430bc, target_021ec988[*(int *)(scene + 0x43e54)]);
  SetAnimationIfChanged(scene + 0x4350c, target_021ec91c[*(int *)(scene + 0x43e54)]);
  SetAnimationIfChanged(scene + 0x4367c, target_021ec970[*(int *)(scene + 0x43e54)]);
  for (int i = 0; i < 2; ++i)
    SetAnimationIfChanged(((SceneSprite *)(scene + 0x43724))[i].animation,
                    (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 4));
}
