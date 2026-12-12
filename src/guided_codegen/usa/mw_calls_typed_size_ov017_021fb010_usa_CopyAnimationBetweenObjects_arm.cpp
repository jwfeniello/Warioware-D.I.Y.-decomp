/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyAnimationBetweenObjects ov017_021fb010_usa_CopyAnimationBetweenObjects
#define SetAnimationCallback target_0200ee5c
#define GetObjectAnimationByte target_02030fec
#define CountObjectAnimations target_02031408
#define ClearObjectAnimationEntry target_0203039c
#define ShowControlWithParams target_02012198
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define SquarePlusOne16 target_02031868
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define CreateObjectAnimation target_0202ed94
#define ActivateButtonAndPlaySound target_02037bd4
#define SetFrameCopySprite_021ff414 target_021ff414
#define RestartControlAnimation target_0200f274
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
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
int GetObjectAnimationByte(u8 *, int), CountObjectAnimations(u8 *, int);
void ClearObjectAnimationEntry(u8 *, int, int),
    target_0202f5e8(u8 *, int, int, int, int, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" void CopyAnimationBetweenObjects(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (!(CountObjectAnimations(*owner, target_021a2c64) == 1 &&
        target_021a2c64 == target_021a2ba4 &&
        target_021a2ba0 == *(int *)(scene + 0xfbd0))) {
    if (CountObjectAnimations(*owner, target_021a2c64) == 1)
      ClearObjectAnimationEntry(*owner, target_021a2c64, target_021a2ba0);
    int dest = GetObjectAnimationByte(*owner, target_021a2c64);
    int source = GetObjectAnimationByte(*owner, target_021a2ba4);
    if (dest == source)
      target_0202f5e8(*owner, target_021a2ba4, target_021a2c64,
                      *(int *)(scene + 0xfbd0), target_021a2ba0, 1, 0, 0);
    else if (dest < source) {
      int shift = (source - dest) * 8;
      target_0202f5e8(*owner, target_021a2ba4, target_021a2c64,
                      *(int *)(scene + 0xfbd0), target_021a2ba0, 1,
                      *(short *)(scene + 0x8e18) + shift,
                      *(short *)(scene + 0x8e1a) + shift);
    } else {
      int shift = (source - dest) * 8;
      target_0202f5e8(*owner, target_021a2ba4, target_021a2c64,
                      *(int *)(scene + 0xfbd0), target_021a2ba0, 1,
                      shift - *(short *)(scene + 0x8e18),
                      shift - *(short *)(scene + 0x8e1a));
    }
  }
  SetAnimationCallback(scene + 39696, 0, target_020bfc00);
  SetAnimationCallback(scene + 40648, 0, target_020bfc00);
  SetAnimationCallback(scene + 41600, 0, target_020bfc00);
  ShowControlWithParams(scene + 0xf7d8, 2, 16, 1, 1);
  MemberCallbackRecord cb = target_02205524[49];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xf88c) = cb;
}
