/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTimeline_021eaf94 ov026_021eaf94_usa_UpdateSceneTimeline
#define gPlayTempo target_020c0b70
#define SetSceneSpriteFromTransferValue target_021ec804
#define SelectTimedEntry target_021ebc74
#define SetSceneBackground target_021ec000
#define UpdateSceneTimelineControl target_021ec6f0
#define StartSceneSpriteMotion target_021ec780
/* NAMES END */
#include "src/guided_codegen/usa/ov026_scene_animation.h"
extern "C" {
extern FrameStep target_021ecae4[];
extern short target_021ec9d0[];
extern int gPlayTempo;
}
extern "C" void UpdateSceneTimeline_021eaf94(u8 *scene, int time) {
  SetSceneSpriteFromTransferValue(scene);
  int frame = time >> 12;
  if (scene[0x43e5c])
    return;
  int image = SelectTimedEntry(scene, frame, target_021ecae4, 6, 0);
  SetSceneBackground(scene, image);
  if (frame > 60)
    scene[0x43e5c] = 1;
  if (*(int *)(scene + 0x43e60) == 0 && frame >= 60)
    UpdateSceneTimelineControl(scene, target_021ec9d0[*(int *)(scene + 0x43e54)]);
  if (*(int *)(scene + 0x43e60) == 1 && frame >= 240 - 2880 / gPlayTempo)
    StartSceneSpriteMotion(scene);
}
