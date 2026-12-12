/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuEntryTab ov002_021e2114_usa_SelectMenuEntryTab
#define StartWidgetMotionDefault target_0200d75c
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define MoveControlToControl target_0200ef78
#define UpdateAnimationTimer target_0200d814
#define UpdateMenuEntryTabsAndPreview target_021e832c
#define DrawMenuEntryDetails target_021e8550
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2c7c, target_021a2cc4;
void PlayEntrySoundEffect_021e66b0(u8 *, u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    SetEntryAnimation(u8 *, int, int), MoveControlToControl(u8 *, u8 *),
    UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    UpdateMenuEntryTabsAndPreview(u8 *, int), DrawMenuEntryDetails(u8 *);
}

extern "C" void SelectMenuEntryTab(u8 *scene, u8 *widget) {
  if (target_021a2c7c == widget[188])
    return;
  PlayEntrySoundEffect_021e66b0(scene, widget, 0);
  target_021a2c7c = widget[188];
  target_021a2cc4 = 0;
  MoveSpriteToObjectPos(scene + 0x7514, widget, 8, 4);
  SetEntryAnimation(scene + 0x7514, 0, target_021a2c7c);
  MoveControlToControl(scene + 0xadfc, scene + 0x913c + target_021a2cc4 * 368);
  u8 *anim = scene + 0x9088;
  *(short *)(anim + 20) = 0;
  *(short *)(anim + 22) = 0;
  UpdateAnimationTimer(anim);
  StartWidgetMotionDefault(anim, 0, -1, 256, 0, 4);
  StartWidgetMotionDefault(anim, 8, -1, 0, 0, 0);
  MemberCallbackRecord callback = target_021ef7c0[17];
  callback.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x90c0) = callback;
  UpdateMenuEntryTabsAndPreview(scene, 0);
  DrawMenuEntryDetails(scene);
}
