/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneRound ov020_021e3cc0_usa_StartSceneRound
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define NextMicrogameRandomValue target_01ff8024
#define SetWidgetSpritePriority target_0200a90c
#define SetSceneTrackPitch target_021e41c4
#define CopySceneWidgetState target_0203d4b8
#define GetSceneRoundValue target_021e4c80
/* NAMES END */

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
void SetControlVisibility(u8 *, int), SetWidgetSpritePriority(u8 *),
    ApplySpriteIfEnabled(u8 *, int), SetSceneTrackPitch(u8 *),
    CopySceneWidgetState(u8 *, u8 *);
int GetSceneRoundValue(u8 *);
unsigned NextMicrogameRandomValue(u8 *);
}
struct SpriteRecord {
  u8 bytes[0x174];
};
extern "C" void StartSceneRound(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  *(int *)(self + 0x411e4) = 0;
  *(int *)(self + 0x411e8) = 0;
  SetControlVisibility(self + 0x27dc, 0);
  SetControlVisibility(self + 0x294c, 0);
  *(int *)(self + 0x2a20) = 0;
  *(int *)(self + 0x2a24) = 0;
  ((Flags *)(self + 0x2a2b))->active = 1;
  SetWidgetSpritePriority(self + 0x2a14);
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
  SetControlVisibility(self + 0xd3f4, 1);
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
    ApplySpriteIfEnabled(self + 0x411c8, offset + 0x181);
    ApplySpriteIfEnabled(self + 0x411d0, offset + 0x20d);
  }
  obj->slot47();
  SetSceneTrackPitch(self);
  if (!GetSceneRoundValue(self))
    return;
  for (int i = 0; i < 8; ++i)
    SetControlVisibility(self + 0xbe04 + i * 0x174, 0);
  int count = *(int *)(self + 0x41210);
  int order[24];
  for (int i = 0; i < count; ++i)
    order[i] = i;
  for (int i = count - 1; i > 0; --i) {
    int j = NextMicrogameRandomValue(target_01ffe200) % (i + 1);
    int t = order[i];
    order[i] = order[j];
    order[j] = t;
  }
  if (count > 8)
    count = 8;
  for (int i = 0; i < count; ++i) {
    SetControlVisibility(((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i]), 1);
    ((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i])[0x172] |= 64;
    int x = (NextMicrogameRandomValue(target_01ffe200) & 31) + 112;
    *(short *)(((u8 *)&((SpriteRecord *)self)[7 - i]) + 0xbe18) = x;
    *(short *)(((u8 *)&((SpriteRecord *)self)[7 - i]) + 0xbe1a) = 120;
    CopySceneWidgetState(((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i]),
                    self + 0x7844 + order[i] * 0x174);
    ((SceneSprite *)((u8 *)&((SpriteRecord *)(self + 0xbe04))[7 - i]))
        ->slot3(0);
  }
}
