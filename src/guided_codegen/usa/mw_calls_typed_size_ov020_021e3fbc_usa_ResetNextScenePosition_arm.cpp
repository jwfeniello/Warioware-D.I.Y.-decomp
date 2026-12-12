/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetNextScenePosition ov020_021e3fbc_usa_ResetNextScenePosition
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" void SetControlVisibility(void *, int);
extern "C" void
ResetNextScenePosition(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  *(int *)(self + 0x411e4) = 0;
  *(int *)(self + 0x411e8) = 0;
  ++*(int *)(self + 0x411fc);
  *(int *)(self + 0x4120c) = 0;
  {
    ScenePoint p = {target_021e77e0.positions[8].x,
                    target_021e77e0.positions[8].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  SetControlVisibility(self + 0xd3f4, 0);
  obj->slot68();
}
