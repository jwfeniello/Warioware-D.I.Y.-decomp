/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateLoopingSceneResources ov020_021e2e28_usa_UpdateLoopingSceneResources
#define ScalePaletteColors target_02007d10
#define UpdatePaletteCycleAnimation target_021e45ac
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define SetControlVisibility target_0200ea20
#define SetSceneTrackPitch target_021e41c4
#define StartSceneRound target_021e3cc0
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
UpdateLoopingSceneResources(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  (*(int *)(self + 0x411e4)) += 0x1000;
  if ((*(int *)(self + 0x411e4)) > 0xf0000)
    (*(int *)(self + 0x411e4)) -= 0xf0000;
  if ((*(int *)(self + 0x411e4)) >= 0xa000) {
    {
      ScenePoint p = {target_021e77e0.positions[26].x,
                      target_021e77e0.positions[26].y - 112};
      *(ScenePoint *)(self + 0x2760) = p;
    }
  }
  ScalePaletteColors(target_021a0a6c, 0, 144, 0, 30);
  ScalePaletteColors(target_021a0a84, 0, 144, 0, 30);
  ScalePaletteColors(target_021a0a78, 0, 144, 0, 30);
  ScalePaletteColors(target_021a0a90, 0, 144, 0, 30);
  obj->slot73((*(int *)(self + 0x411e4)));
  int offset = (*(int **)self)[-3];
  UpdatePaletteCycleAnimation(self, *(int *)(self + offset + 0x1c));
}
