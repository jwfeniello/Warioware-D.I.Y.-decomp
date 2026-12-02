
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
struct SceneSprite {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3(int);
};
struct Flags {
  unsigned char active : 1;
};
extern "C" {
extern int target_021a2c38, target_021a2c54, target_021a2c78;
extern u8 target_01ffe200[];
void target_0200ea20(u8 *, int), target_0200a90c(u8 *),
    target_02005b84(u8 *, int), target_021e41c4(u8 *),
    target_0203d4b8(u8 *, u8 *);
int target_021e4c80(u8 *);
unsigned target_01ff8024(u8 *);
}
struct SpriteRecord {
  u8 bytes[0x174];
};
extern "C" void ov020_021e3cc0_usa_StartSceneRound(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  *(int *)(self + 0x411e4) = 0;
  *(int *)(self + 0x411e8) = 0;
  target_0200ea20(self + 0x27dc, 0);
  target_0200ea20(self + 0x294c, 0);
  *(int *)(self + 0x2a20) = 0;
  *(int *)(self + 0x2a24) = 0;
  ((Flags *)(self + 0x2a2b))->active = 1;
  target_0200a90c(self + 0x2a14);
  {
    ScenePoint p = {target_021e77e0.positions[19].x,
                    target_021e77e0.positions[19].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  {
    ScenePoint p = {target_021e77e0.positions[21].x,
                    target_021e77e0.positions[21].y - 112};
    *(ScenePoint *)(self + 0x2b18) = p;
  }
  target_0200ea20(self + 0xd3f4, 1);
  switch (target_021a2c38) {
  case 0:
  case 2:
  case 3:
  case 4:
  case 10:
    target_021a2c54 = 0;
    break;
  }
  if (++*(int *)(self + 0x411f8) > 99999999)
    *(int *)(self + 0x411f8) = 99999999;
  ++*(int *)(self + 0x4120c);
  if (target_021a2c38 == 2 && target_021a2c78 == 1) {
    int offset = ((*(int *)(self + 0x4120c) - 1) % 13) * 4;
    target_02005b84(self + 0x411c8, offset + 0x181);
    target_02005b84(self + 0x411d0, offset + 0x20d);
  }
  obj->slot47();
  target_021e41c4(self);
  if (!target_021e4c80(self))
    return;
  for (int i = 0; i < 8; ++i)
    target_0200ea20(self + 0xbe04 + i * 0x174, 0);
  int count = *(int *)(self + 0x41210);
  int order[24];
  for (int i = 0; i < count; ++i)
    order[i] = i;
  for (int i = count - 1; i > 0; --i) {
    int j = target_01ff8024(target_01ffe200) % (i + 1);
    int t = order[i];
    order[i] = order[j];
    order[j] = t;
  }
  if (count > 8)
    count = 8;
  for (int i = 0; i < count; ++i) {
    target_0200ea20(((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i]), 1);
    ((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i])[0x172] |= 64;
    int x = (target_01ff8024(target_01ffe200) & 31) + 112;
    *(short *)(((u8 *)&((SpriteRecord *)self)[7 - i]) + 0xbe18) = x;
    *(short *)(((u8 *)&((SpriteRecord *)self)[7 - i]) + 0xbe1a) = 120;
    target_0203d4b8(((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i]),
                    self + 0x7844 + order[i] * 0x174);
    ((SceneSprite *)((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i]))
        ->slot3(0);
  }
}
