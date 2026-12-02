#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70, target_021a2c38, target_021a2c44, target_021a2c78;
extern u8 target_020c97d8[];
extern ScenePoint target_020bfc00;
int target_021e1980(u8 *), target_021e4fc8(u8 *), target_021e4d1c(u8 *);
void target_021e4e28(u8 *), target_021e089c(u8 *, int), target_021e3fbc(u8 *),
    target_021e41c4(u8 *), target_021e3cc0(u8 *), target_02005b84(u8 *, int),
    target_0208c230(u8 *, int), target_02012198(u8 *, int, int, int, int),
    target_021e4794(u8 *), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int);
}
extern "C" void ov020_021e2020_usa_FinishTimedSceneRound(SceneStepObject *obj) {
  int reached;
  int delta;
  int limit;
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  limit = ((*(int *)(self + 0x41200)) + 240) << 12;
  reached = (*(int *)(self + 0x411e4)) >= limit;
  (*(int *)(self + 0x411e4)) += (target_020c0b70 << 12) / 120;
  delta =
      (*(int *)(self + 0x411e4)) - (((*(int *)(self + 0x41200)) + 135) << 12);
  if (target_021a2c38 == 1 && target_021e1980(target_020c97d8))
    (*(int *)(self + 0x411e4)) = limit;
  if (self[0xd680]) {
    if ((self[0x409b1] || self[0x409b2]) &&
        (*(int *)(self + 0x411f4)) < target_021a2c44)
      obj->slot63(delta);
    else
      obj->slot61(delta);
  } else
    obj->slot62(delta);
  if (reached || (*(int *)(self + 0x411e4)) < limit)
    return;
  if (!target_021e4fc8(self + 0x409ac)) {
    int first = self[0x409b1], second = self[0x409b2];
    if (self[0xd680] && (first || second) &&
        (*(int *)(self + 0x411f4)) < target_021a2c44)
      ++(*(int *)(self + 0x411f4));
    target_021e4e28(self + 0x409ac);
    target_021e089c(self + 0xd640, target_020c0b70);
    if ((first || second) && target_021e4d1c(self)) {
      target_021e3fbc(self);
      return;
    }
    if (self[0x409b0] && !(target_021a2c38 == 2 && target_021a2c78 == 1)) {
      (*(int *)(self + 0x411e4)) = 0;
      (*(int *)(self + 0x411e8)) = 0;
      obj->slot64();
      target_021e41c4(self);
      {
        ScenePoint p = {target_021e77e0.positions[4].x,
                        target_021e77e0.positions[4].y - 112};
        *(ScenePoint *)(self + 0x2760) = p;
      }
    } else if (self[0x409b1]) {
      (*(int *)(self + 0x411e4)) = 0;
      (*(int *)(self + 0x411e8)) = 0;
      obj->slot66();
      {
        ScenePoint p = {target_021e77e0.positions[0].x,
                        target_021e77e0.positions[0].y - 112};
        *(ScenePoint *)(self + 0x2760) = p;
      }
      if (target_021a2c38 == 2 && target_021a2c78 == 1) {
        target_02005b84(self + 0x411c8, 0x1b5);
        target_02005b84(self + 0x411d0, 0x241);
      }
      target_021e41c4(self);
    } else
      target_021e3cc0(self);
    return;
  }
  if (target_021a2c38 == 1 || target_021a2c38 == 3 ||
      (unsigned)(target_021a2c38 - 6) <= 5) {
    *(ScenePoint *)(self + 0x2760) = target_020bfc00;
    target_0208c230(self + 0x411c8, 30);
    if (target_021a2c38 == 1)
      target_02012198(self + 0xd564, 2, 1, 1, 1);
    else
      target_02012198(self + 0xd564, 2, 16, 1, 1);
    {
      ScenePoint p = {target_021e77e0.positions[13].x,
                      target_021e77e0.positions[13].y - 112};
      *(ScenePoint *)(self + 0xd618) = p;
    }
    if (target_021a2c38 == 10)
      target_021e4794(self);
  } else {
    target_020c0b70 = 120;
    target_0200ea20(self + 0xd3f4, 0);
    target_0200ea20(self + 0x2704, 0);
    target_0200ea20(self + 0x6bac, 1);
    target_02005ba4(self + 0x411c8, 0x17b);
    obj->slot70();
    {
      ScenePoint p = {target_021e77e0.positions[20].x,
                      target_021e77e0.positions[20].y - 112};
      *(ScenePoint *)(self + 0x2760) = p;
    }
    target_0200ea20(self + 0xc9a4, 0);
    target_0200ea20(self + 0xca80, 0);
    target_021e4794(self);
  }
}
