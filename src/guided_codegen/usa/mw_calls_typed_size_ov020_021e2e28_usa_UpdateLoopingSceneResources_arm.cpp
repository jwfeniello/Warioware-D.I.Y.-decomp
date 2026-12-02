
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70;
void target_01ffae8c(u8 *), target_0200ea20(u8 *, int), target_021e41c4(u8 *),
    target_021e3cc0(u8 *), target_021e45ac(u8 *, int),
    target_02007d10(u8 *, int, int, int, int);
extern u8 target_021a0a6c[], target_021a0a84[], target_021a0a78[],
    target_021a0a90[];
}
extern "C" void
ov020_021e2e28_usa_UpdateLoopingSceneResources(SceneStepObject *obj) {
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
  target_02007d10(target_021a0a6c, 0, 144, 0, 30);
  target_02007d10(target_021a0a84, 0, 144, 0, 30);
  target_02007d10(target_021a0a78, 0, 144, 0, 30);
  target_02007d10(target_021a0a90, 0, 144, 0, 30);
  obj->slot73((*(int *)(self + 0x411e4)));
  int offset = (*(int **)self)[-3];
  target_021e45ac(self, *(int *)(self + offset + 0x1c));
}
