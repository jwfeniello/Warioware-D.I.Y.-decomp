#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70, target_021a2c38, target_021a2c78;
int target_01ffdd64(u8 *), target_01ffddbc(u8 *), target_01ffde14(u8 *),
    target_01ffd2b8(u8 *);
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, int),
    target_02005ba4(u8 *, int), target_0200a90c(u8 *), target_01ffae8c(u8 *),
    target_02005b84(u8 *, int), target_021e41c4(u8 *);
}
extern "C" void ov020_021e1a74_usa_UpdateSceneSequence(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  int delta =
      (*(int *)(self + 0x411e4) += (target_020c0b70 << 12) / 120) - 0x78000;
  obj->slot53(delta);
  if (!self[0xd664]) {
    if (target_01ffdd64(self + 0xd640)) {
      target_0200ea20(self + 0x294c, 1);
      *(int *)(self + 0x2a20) = 0;
      *(int *)(self + 0x2a24) = 0;
      target_0200aa2c(self + 0x2a14, 3);
      target_02005ba4(self + 0x411c0, 0);
    }
    if (target_01ffddbc(self + 0xd640)) {
      target_0200ea20(self + 0x294c, 1);
      *(int *)(self + 0x2a20) = 0;
      *(int *)(self + 0x2a24) = 0;
      target_0200aa2c(self + 0x2a14, 4);
      target_02005ba4(self + 0x411c0, 1);
    }
    if (target_01ffde14(self + 0xd640)) {
      target_0200ea20(self + 0x294c, 1);
      *(int *)(self + 0x2a20) = 0;
      *(int *)(self + 0x2a24) = 0;
      target_0200aa2c(self + 0x2a14, 5);
      target_02005ba4(self + 0x411c0, 2);
    }
    if ((unsigned)(self[0x296c] << 28) >> 31) {
      if (*(int *)(self + 0x2a20) < 4096) {
        *(int *)(self + 0x2a20) += 512;
        *(int *)(self + 0x2a24) += 512;
      } else {
        *(int *)(self + 0x2a20) = 4096;
        *(int *)(self + 0x2a24) = 4096;
      }
      target_0200a90c(self + 0x2a14);
    }
  }
  target_01ffae8c(self + 0xd640);
  if (!target_01ffd2b8(self + 0xd640))
    return;
  if (self[0xd664])
    *(int *)(self + 0x41200) = delta / 4096;
  target_0200ea20(self + 0x294c, 0);
  {
    ScenePoint p = {target_021e77e0.positions[2].x,
                    target_021e77e0.positions[2].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  if (target_021a2c38 == 2 && target_021a2c78 == 1) {
    int offset = ((*(int *)(self + 0x4120c) - 1) % 13) * 4;
    if (self[0xd680]) {
      target_02005b84(self + 0x411c8, offset + 0x183);
      target_02005b84(self + 0x411d0, offset + 0x20f);
    } else {
      target_02005b84(self + 0x411c8, offset + 0x184);
      target_02005b84(self + 0x411d0, offset + 0x210);
    }
  }
  obj->slot54();
  target_021e41c4(self);
}
