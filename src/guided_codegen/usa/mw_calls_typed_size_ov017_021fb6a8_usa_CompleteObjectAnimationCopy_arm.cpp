/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteObjectAnimationCopy ov017_021fb6a8_usa_CompleteObjectAnimationCopy
#define SetAnimationCallback target_0200ee5c
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationCapacity target_02031200
#define SetFrameCopySprite_021ff414 target_021ff414
#define RefreshObjectAnimationControls target_021fe5a8
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2c64, target_021a2ba4, target_021a2ba0;
extern MemberCallbackRecord target_02205524[];
int GetFreeObjectTileCount(u8 *), GetObjectAnimationCapacity(u8 *, int, int);
void PlaySoundEffect(u8 *, int), SetFrameCopySprite_021ff414(u8 *, int),
    target_0202f5e8(u8 *, int, int, int, int, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), RefreshObjectAnimationControls(u8 *),
    RestartControlAnimation(u8 *, int);
}

extern "C" void CompleteObjectAnimationCopy(u8 *scene) {
  int frame;
  int cost;
  u8 **const game = &target_021cb850;
  u8 *s = scene;
  frame = *(int *)(s + 0x44) >> 12;
  cost = GetObjectAnimationCapacity(*game, target_021a2c64, *(int *)(s + 0xfbc4));
  if (frame <= cost && !(frame & 1))
    PlaySoundEffect(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  SetFrameCopySprite_021ff414(s, GetFreeObjectTileCount(*game) - frame);
  if (*(int *)(s + 0x44) >= (cost + 30) * 4096) {
    *(MemberCallbackRecord *)(s + 0x94) = target_020bfc00;
    target_0202f5e8(*game, target_021a2ba4, target_021a2ba4,
                    *(int *)(s + 0xfbc4), *(int *)(s + 0xfbd0), 1, 0, 0);
    SetAnimationCallback(s + 0xc84, 0, target_020bfc00);
    MoveWidgetToAbsolutePositionAlt(s + 0x35b0, 0, 0, 8, 4);
    SetAnimationCallback(s + 0x9ec8, 0, target_020bfc00);
    SetAnimationCallback(s + 0xa280, 0, target_020bfc00);
    MoveWidgetToAbsolutePositionAlt(s + 0xa918, 0, 0, 8, 4);
    target_021a2ba0 = *(int *)(s + 0xfbd0);
    *(int *)(s + 0xfbc4) = -1;
    RefreshObjectAnimationControls(s);
    RestartControlAnimation(s + 0x38, 8);
    MemberCallbackRecord cb = target_02205524[96];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = cb;
    PlaySoundEffect(s + 0x2668, 35);
  }
}
