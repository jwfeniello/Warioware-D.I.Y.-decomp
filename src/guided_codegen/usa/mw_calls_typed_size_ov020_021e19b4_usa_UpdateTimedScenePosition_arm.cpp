/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTimedScenePosition ov020_021e19b4_usa_UpdateTimedScenePosition
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define LoadSoundDataWhenIdle target_02005fb0
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c38, target_021a2c78, target_020c0b70;
extern u8 target_020ca010[];
void LoadSoundDataWhenIdle(u8 *, int, int), UpdateMicrogameInputAndSimulation(u8 *);
}
extern "C" void
UpdateTimedScenePosition(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  int pos =
      (*(int *)(self + 0x411e4) += (target_020c0b70 << 12) / 120) - 0x78000;
  if (pos < 0xa000) {
    obj->slot51(pos);
  } else {
    {
      ScenePoint p = {target_021e77e0.positions[17].x,
                      target_021e77e0.positions[17].y - 112};
      *(ScenePoint *)(self + 0x2760) = p;
    }
    obj->slot52();
  }
  UpdateMicrogameInputAndSimulation(self + 0xd640);
}
