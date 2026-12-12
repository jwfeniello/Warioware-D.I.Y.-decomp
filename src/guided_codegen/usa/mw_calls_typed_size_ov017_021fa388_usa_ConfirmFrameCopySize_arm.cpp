/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmFrameCopySize ov017_021fa388_usa_ConfirmFrameCopySize
#define GetObjectAnimationByte target_02030fec
#define SetWidgetPosition target_0200e560
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationByte16 target_02031458
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define CountObjectAnimations target_02031408
#define GetObjectAnimationCapacity target_02031200
#define GetObjectFrameTileCount target_0203127c
#define SquarePlusOne16 target_02031868
#define CreateObjectAnimation target_0202ed94
#define SetFrameCopySprite_021ff414 target_021ff414
#define SetObjectCapacitySprite_021ff348 target_021ff348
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
extern "C" {
extern int target_021a2ba4;
int CountObjectAnimations(u8 *, int), GetObjectAnimationCapacity(u8 *, int, int),
    GetObjectAnimationByte(u8 *, int);
void SetWidgetPosition(u8 *, int, int);
}

extern "C" void ConfirmFrameCopySize(u8 *scene, u8 *button) {
  int frames;
  int space;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  frames = GetObjectAnimationByte16(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
  space = GetFreeObjectTileCount(*owner);
  if (CountObjectAnimations(*owner, target_021a2c64) == 1)
    space += GetObjectAnimationCapacity(*owner, target_021a2c64, target_021a2ba0);
  if (space < *(int *)(scene + 0xfbcc) * frames) {
    PlaySoundEffect(scene + 0x2668, 3);
    ShowSelectionPromptMessage(scene, 0x100001, scene + 0x2604, 512);
    MemberCallbackRecord cb = target_02205524[61];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(scene, target_020bfc00, cb);
    return;
  }
  scene[88] |= 128;
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  MoveWidgetToAbsolutePositionAlt(scene + 0xa918, 72, 0, 8, 4);
  SetAnimationCallback(scene + 0xc84, 0, target_020bfc00);
  RestartControlAnimation(scene + 56, 8);
  int size = GetObjectAnimationByte(*owner, target_021a2c64);
  if (size == GetObjectAnimationByte(*owner, target_021a2ba4)) {
    SetAnimationActive(scene + 0x32d0, 0);
    MemberCallbackRecord cb = target_02205524[60];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
  } else {
    SetWidgetPosition(scene + 0x8c70, 0, 0);
    SetWidgetPosition(scene + 0x8de0, 0, 0);
    MemberCallbackRecord cb = target_02205524[32];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
  }
}
