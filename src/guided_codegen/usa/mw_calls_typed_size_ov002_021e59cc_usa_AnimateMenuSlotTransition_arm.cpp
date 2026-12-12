/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateMenuSlotTransition ov002_021e59cc_usa_AnimateMenuSlotTransition
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define CopyTilesWithDefault target_01ff87cc
#define LoadMenuPanelTiles target_021e7200
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern int target_020c94f4[], target_021a2bdc, target_021a2be0;
extern MemberCallbackRecord target_021ef7c0[];
void UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    CopyTilesWithDefault(u8 *, int, int), LoadMenuPanelTiles(u8 *, int, int);
}

extern "C" void AnimateMenuSlotTransition(u8 *scene,
                                                             int selected) {
  target_020c94f4[131] = 0;
  target_020c94f4[133] = 255;
  target_020c94f4[122] = 0;
  target_020c94f4[143] = 0;
  u8 *anim = scene + 0x18084;
  short initial = *(short *)(anim + 20);
  UpdateAnimationTimer(anim);
  StartWidgetMotionDefault(anim, 0, -1, initial, 0, 1);
  StartWidgetMotionDefault(anim, 8, -1, -255, 0, 0);
  MemberCallbackRecord base, first, second, dest;
  base = target_021ef7c0[73];
  base.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x180bc) = base;
  if (selected) {
    first = target_021ef7c0[72];
    first.encodedThisAdjustment -= 112;
    dest = first;
  } else {
    second = target_021ef7c0[71];
    second.encodedThisAdjustment -= 112;
    dest = second;
  }
  *(MemberCallbackRecord *)(scene + 0x18114) = dest;
  if (!selected) {
    CopyTilesWithDefault(scene + 0x2660, 37, 0);
    LoadMenuPanelTiles(scene, target_021a2bdc, target_021a2be0);
  }
}
