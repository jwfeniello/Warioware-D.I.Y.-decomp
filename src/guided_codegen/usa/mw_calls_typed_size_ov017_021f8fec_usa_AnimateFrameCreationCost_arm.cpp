/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateFrameCreationCost ov017_021f8fec_usa_AnimateFrameCreationCost
#define GetFreeObjectTileCount target_0203135c
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define SquarePlusOne16 target_02031868
#define PlaySoundEffect target_02005ba4
#define SetFrameCopySprite_021ff414 target_021ff414
#define RestartControlAnimation target_0200f274
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define CreateObjectAnimation target_0202ed94
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
unsigned short GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectAnimationByte16(u8 *, int, int), SquarePlusOne16(int);
void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    CreateObjectAnimation(u8 *, int, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetFrameCopySprite_021ff414(u8 *, int), RestartControlAnimation(u8 *, int),
    SetObjectCapacitySprite_021ff348(u8 *, int), SetAnimationActive(u8 *, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int);
}

extern "C" void AnimateFrameCreationCost(u8 *scene) {
  int timer = *(int *)(scene + 68);
  int used = timer >> 12;
  int cost = SquarePlusOne16(scene[0xfbc0]);
  if (cost >= used && (used & 1))
    PlaySoundEffect(scene + 0x2668, 39);
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (used > cost)
    used = cost;
  SetFrameCopySprite_021ff414(scene, cost + GetFreeObjectTileCount(*owner) - used);
  if (*(int *)(scene + 68) >= (cost + 30) * 4096) {
    *(MemberCallbackRecord *)(scene + 148) = target_020bfc00;
    target_021a2ba0 = *(int *)(scene + 0xfbd0);
    scene[88] |= 128;
    RestartControlAnimation(scene + 56, 8);
    {
      MemberCallbackRecord cb = target_02205524[84];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 236) = cb;
    }
    SetObjectCapacitySprite_021ff348(scene, cost + GetFreeObjectTileCount(*owner) - used);
    SetAnimationActive(scene + 0x2750, 0);
    SetAnimationActive(scene + 0x2ff0, 0);
    SetAnimationCallback(scene + 0x9ec8, 0, target_020bfc00);
    {
      MemberCallbackRecord cb = target_02205524[83];
      cb.encodedThisAdjustment -= 112;
      SetAnimationCallback(scene + 0xa280, 0, cb);
    }
    MoveWidgetToAbsolutePositionAlt(scene + 0xa918, 72, 0, 8, 4);
  }
}
