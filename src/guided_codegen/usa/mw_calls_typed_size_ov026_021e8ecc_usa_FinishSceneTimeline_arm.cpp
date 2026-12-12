/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishSceneTimeline ov026_021e8ecc_usa_FinishSceneTimeline
#define SetAnimationIfChanged target_0200aa6c
#define gPlayMaxLives target_021a2c44
#define SetSceneBackground target_021ec000
#define SelectTimedEntry target_021ebc74
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern short target_021ec97c[], target_021ec94c[], target_021eca18[],
    target_021ec9dc[], target_021eca0c[];
extern int gPlayMaxLives;
extern FrameStep target_021ecbac[];
}
extern "C" int FinishSceneTimeline(u8 *scene, int time) {
  if (scene[0x43e64])
    return 1;
  int frame = time >> 12;
  SetSceneBackground(scene,
                  SelectTimedEntry(scene, frame, target_021ecbac, 15, 12));
  if (frame > 120) {
    SetAnimationIfChanged(scene + 0x430bc,
                    target_021ec97c[*(int *)(scene + 0x43e54)]);
    for (int i = 0; i < gPlayMaxLives; i++)
      SetAnimationIfChanged(((SceneSprite *)(scene + 0x42a34))[i].animation,
                      (short)(target_021ec9dc[*(int *)(scene + 0x43e54)] + 1));
    if (*(int *)(scene + 0x43e58) != -1)
      SetControlVisibility(scene + 0x43b74, 1);
    for (int i = 0; i < 2; ++i)
      SetAnimationIfChanged(((SceneSprite *)(scene + 0x43724))[i].animation,
                      (short)(target_021eca0c[*(int *)(scene + 0x43e54)] + 1));
    SetAnimationIfChanged(scene + 0x4350c,
                    target_021ec94c[*(int *)(scene + 0x43e54)]);
    SetAnimationIfChanged(scene + 0x4367c,
                    target_021eca18[*(int *)(scene + 0x43e54)]);
  }
  return frame >= 240;
}
