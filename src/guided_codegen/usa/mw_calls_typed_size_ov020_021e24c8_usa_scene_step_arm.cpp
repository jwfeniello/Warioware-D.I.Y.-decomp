/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepSceneScroll_Slot65 ov020_021e24c8_usa_scene_step
#define StartSceneRound target_021e3cc0
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" int target_020c0b70;
extern "C" void StartSceneRound(void *);

extern "C" void StepSceneScroll_Slot65(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  int step = (target_020c0b70 << 12) / 120;
  int &position = *(int *)(self + 0x411e4);
  position += step;
  obj->slot65(position);
  if (position >= 0xf0000)
    StartSceneRound(self);
}
