/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetConditionalScenePosition ov020_021e4034_usa_ResetConditionalScenePosition
#define LoadSoundDataWhenIdle target_02005fb0
#define UpdateMicrogameInputAndSimulation target_01ffae8c
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c38, target_021a2c78, target_020c0b70;
extern u8 target_020ca010[];
void LoadSoundDataWhenIdle(u8 *, int, int), UpdateMicrogameInputAndSimulation(u8 *);
}
extern "C" void
ResetConditionalScenePosition(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (target_021a2c38 == 2 && target_021a2c78 == 1)
    LoadSoundDataWhenIdle(target_020ca010, 1, 38);
  *(int *)(self + 0x411e4) = 0;
  *(int *)(self + 0x411e8) = 0;
  *(int *)(self + 0x4120c) = 0;
  {
    ScenePoint p = {target_021e77e0.positions[15].x,
                    target_021e77e0.positions[15].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  obj->slot74();
}
