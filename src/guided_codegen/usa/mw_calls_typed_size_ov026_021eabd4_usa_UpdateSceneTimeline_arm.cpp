/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTimeline_021eabd4 ov026_021eabd4_usa_UpdateSceneTimeline
#define gPlayTempo target_020c0b70
#define SetSceneSpriteFromTransferValue target_021ec804
#define SelectTimedEntry target_021ebc74
#define SetSceneBackground target_021ec000
#define UpdateSceneTimelineControl target_021ec6f0
#define StartSceneSpriteMotion target_021ec780
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021ecb44[];
extern short target_021ec9f4[];
extern int gPlayTempo;
}
extern "C" void UpdateSceneTimeline_021eabd4(u8 *scene, int time) {
  SetSceneSpriteFromTransferValue(scene);
  int frame = time >> 12;
  int image = SelectTimedEntry(scene, frame, target_021ecb44, 6, 5);
  SetSceneBackground(scene, image);
  if (*(int *)(scene + 0x43e60) == 0 && frame >= 30)
    UpdateSceneTimelineControl(scene, target_021ec9f4[*(int *)(scene + 0x43e54)]);
  if (*(int *)(scene + 0x43e60) == 1 && frame >= 240 - 2880 / gPlayTempo)
    StartSceneSpriteMotion(scene);
}
