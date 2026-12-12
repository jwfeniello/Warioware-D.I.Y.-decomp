/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSequence ov020_021e1a74_usa_UpdateSceneSequence
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define IsSequenceBeatMinus13 target_01ffdd64
#define IsSequenceBeatMinus9 target_01ffddbc
#define IsSequenceBeatMinus5 target_01ffde14
#define IsMicrogameTimeUp target_01ffd2b8
#define SetWidgetSpritePriority target_0200a90c
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define SetSceneTrackPitch target_021e41c4
/* NAMES END */
#include "src/guided_codegen/usa/ov020_scene_step.h"
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70, target_021a2c38, target_021a2c78;
int IsSequenceBeatMinus13(u8 *), IsSequenceBeatMinus9(u8 *), IsSequenceBeatMinus5(u8 *),
    IsMicrogameTimeUp(u8 *);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, int),
    PlaySoundEffect(u8 *, int), SetWidgetSpritePriority(u8 *), UpdateMicrogameInputAndSimulation(u8 *),
    ApplySpriteIfEnabled(u8 *, int), SetSceneTrackPitch(u8 *);
}
extern "C" void UpdateSceneSequence(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  if (self[0x411d8]) {
    obj->slot78();
    return;
  }
  int delta =
      (*(int *)(self + 0x411e4) += (target_020c0b70 << 12) / 120) - 0x78000;
  obj->slot53(delta);
  if (!self[0xd664]) {
    if (IsSequenceBeatMinus13(self + 0xd640)) {
      SetControlVisibility(self + 0x294c, 1);
      *(int *)(self + 0x2a20) = 0;
      *(int *)(self + 0x2a24) = 0;
      SetSpriteAnimationIndex(self + 0x2a14, 3);
      PlaySoundEffect(self + 0x411c0, 0);
    }
    if (IsSequenceBeatMinus9(self + 0xd640)) {
      SetControlVisibility(self + 0x294c, 1);
      *(int *)(self + 0x2a20) = 0;
      *(int *)(self + 0x2a24) = 0;
      SetSpriteAnimationIndex(self + 0x2a14, 4);
      PlaySoundEffect(self + 0x411c0, 1);
    }
    if (IsSequenceBeatMinus5(self + 0xd640)) {
      SetControlVisibility(self + 0x294c, 1);
      *(int *)(self + 0x2a20) = 0;
      *(int *)(self + 0x2a24) = 0;
      SetSpriteAnimationIndex(self + 0x2a14, 5);
      PlaySoundEffect(self + 0x411c0, 2);
    }
    if ((unsigned)(self[0x296c] << 28) >> 31) {
      if (*(int *)(self + 0x2a20) < 4096) {
        *(int *)(self + 0x2a20) += 512;
        *(int *)(self + 0x2a24) += 512;
      } else {
        *(int *)(self + 0x2a20) = 4096;
        *(int *)(self + 0x2a24) = 4096;
      }
      SetWidgetSpritePriority(self + 0x2a14);
    }
  }
  UpdateMicrogameInputAndSimulation(self + 0xd640);
  if (!IsMicrogameTimeUp(self + 0xd640))
    return;
  if (self[0xd664])
    *(int *)(self + 0x41200) = delta / 4096;
  SetControlVisibility(self + 0x294c, 0);
  {
    ScenePoint p = {target_021e77e0.positions[2].x,
                    target_021e77e0.positions[2].y - 112};
    *(ScenePoint *)(self + 0x2760) = p;
  }
  if (target_021a2c38 == 2 && target_021a2c78 == 1) {
    int offset = ((*(int *)(self + 0x4120c) - 1) % 13) * 4;
    if (self[0xd680]) {
      ApplySpriteIfEnabled(self + 0x411c8, offset + 0x183);
      ApplySpriteIfEnabled(self + 0x411d0, offset + 0x20f);
    } else {
      ApplySpriteIfEnabled(self + 0x411c8, offset + 0x184);
      ApplySpriteIfEnabled(self + 0x411d0, offset + 0x210);
    }
  }
  obj->slot54();
  SetSceneTrackPitch(self);
}
