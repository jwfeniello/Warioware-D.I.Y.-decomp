#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" int target_020c0b70;
extern "C" void target_021e3cc0(void *);

extern "C" void ov020_021e24c8_usa_scene_step(SceneStepObject *obj) {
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
    target_021e3cc0(self);
}
