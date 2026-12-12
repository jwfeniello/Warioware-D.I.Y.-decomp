/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScenePositionLimit ov020_021e25c0_usa_UpdateScenePositionLimit
#define SetControlVisibility target_0200ea20
#define SetSceneTrackPitch target_021e41c4
#define StartSceneRound target_021e3cc0
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define UpdatePaletteCycleAnimation target_021e45ac
#define ScalePaletteColors target_02007d10
/* NAMES END */

#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70;
void UpdateMicrogameInputAndSimulation(u8 *), SetControlVisibility(u8 *, int), SetSceneTrackPitch(u8 *),
    StartSceneRound(u8 *), UpdatePaletteCycleAnimation(u8 *, int),
    ScalePaletteColors(u8 *, int, int, int, int);
extern u8 target_021a0a6c[], target_021a0a84[], target_021a0a78[],
    target_021a0a90[];
}
extern "C" void
UpdateScenePositionLimit(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  (*(int *)(self + 0x411e4)) += 0x1000;
  obj->slot69((*(int *)(self + 0x411e4)));
  if ((*(int *)(self + 0x411e4)) < 0x1e0000)
    return;
  if (self[0x409b0]) {
    (*(int *)(self + 0x411e4)) = 0;
    *(int *)(self + 0x411e8) = 0;
    SetControlVisibility(self + 0xd3f4, 1);
    obj->slot64();
    SetSceneTrackPitch(self);
    {
      ScenePoint p = {target_021e77e0.positions[28].x,
                      target_021e77e0.positions[28].y - 112};
      *(ScenePoint *)(self + 0x2760) = p;
    }
  } else {
    SetControlVisibility(self + 0xd3f4, 1);
    StartSceneRound(self);
  }
}
