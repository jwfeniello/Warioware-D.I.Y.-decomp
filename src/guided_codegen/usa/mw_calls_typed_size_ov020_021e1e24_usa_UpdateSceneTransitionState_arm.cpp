/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTransitionState ov020_021e1e24_usa_UpdateSceneTransitionState
#define SetupBgWithResource target_02008fc8
#define CopyTilesWithDefault target_01ff87cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
struct Layer {
  u8 pad[0x64];
  int value;
  u8 tail[0x128 - 0x68];
};
extern "C" {
extern Layer target_020c94f4[2];
extern ScenePoint target_020bfc00;
extern int target_020c0b70, target_021a2c44, target_021a2c38;
extern u8 target_021a0ad0[], target_021a0b20[];
void CopyTilesWithDefault(u8 *, int, int), SetControlVisibility(u8 *, int),
    SetupBgWithResource(u8 *, int, u8 *, int, int);
}
extern "C" void
UpdateSceneTransitionState(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  *(int *)(self + 0x411e4) += (target_020c0b70 << 12) / 120;
  int delta =
      *(int *)(self + 0x411e4) - ((*(int *)(self + 0x41200) + 125) << 12);
  if (delta < 0)
    return;
  if (delta < 0xa000) {
    obj->slot57(delta);
    return;
  }
  target_020c94f4[0].value = 0;
  target_020c94f4[1].value = 0;
  CopyTilesWithDefault(self + 0x2558, 52, 0);
  SetupBgWithResource(target_021a0ad0, 0, self + 0x2618, 0x780, 0x600);
  SetupBgWithResource(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
  *(ScenePoint *)(self + 0x2b18) = target_020bfc00;
  SetControlVisibility(self + 0x27dc, 0);
  {
    ScenePoint p = {target_021e77e0.positions[3].x,
                    target_021e77e0.positions[3].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  if (!self[0xd680] && *(int *)(self + 0x411f4) >= 1)
    --*(int *)(self + 0x411f4);
  if (self[0xd680]) {
    if ((self[0x409b1] || self[0x409b2]) &&
        *(int *)(self + 0x411f4) < target_021a2c44 && target_021a2c38 != 10)
      obj->slot60();
    else
      obj->slot58();
  } else
    obj->slot59();
}
