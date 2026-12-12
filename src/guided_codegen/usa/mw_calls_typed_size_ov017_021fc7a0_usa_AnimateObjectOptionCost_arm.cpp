/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateObjectOptionCost ov017_021fc7a0_usa_AnimateObjectOptionCost
#define SquarePlusOne16 target_02031868
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define DrawNumberAlt target_02037ad4
#define SetAnimationCallback target_0200ee5c
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte15 target_020310a4
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_022010b8[], target_021a2ba0;
extern u8 target_021cad24[], target_021a0ad0[];
extern MemberCallbackRecord target_02205524[];
int GetObjectAnimationByte16(u8 *, int, int), GetObjectAnimationByte15(u8 *, int, int),
    SquarePlusOne16(int), GetFreeObjectTileCount(u8 *);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    PlaySoundEffect(u8 *, int), DrawNumberAlt(u8 *, int, int, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    SetAnimationActive(u8 *, int), RestartControlAnimation(u8 *, int);
}

extern "C" void AnimateObjectOptionCost(u8 *s) {
  int frame = *(int *)(s + 0x44) >> 12;
  int cost = SquarePlusOne16(s[0xfbc0]);
  if (frame <= cost && (frame & 1))
    PlaySoundEffect(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  int balance =
      cost + GetFreeObjectTileCount(*(u8 **)(target_021cad24 + 0xb2c)) - frame;
  DrawNumberAlt(target_021a0ad0, 23, 6, balance, 3, 15);
  if (*(int *)(s + 0x44) >= (cost + 30) * 4096) {
    *(MemberCallbackRecord *)(s + 0x94) = target_020bfc00;
    target_021a2ba0 = 0;
    SetAnimationCallback(s + 0xc84, 0, target_020bfc00);
    SetAnimationActive(s + 0x1a978, 1);
    s[0x58] |= 128;
    RestartControlAnimation(s + 0x38, 8);
    MemberCallbackRecord cb = target_02205524[28];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = cb;
  }
}
