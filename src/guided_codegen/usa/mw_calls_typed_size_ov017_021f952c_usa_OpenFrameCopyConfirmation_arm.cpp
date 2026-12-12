/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameCopyConfirmation ov017_021f952c_usa_OpenFrameCopyConfirmation
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetObjectAnimationCapacity target_02031200
#define SetControlVisibility target_0200ea20
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte16 target_02031458
#define SquarePlusOne16 target_02031868
#define CreateObjectAnimation target_0202ed94
#define SetFrameCopySprite_021ff414 target_021ff414
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define SetAnimationActive target_0200ee2c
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
struct Active {
  u8 bit : 1, rest : 7;
};
extern "C" {
extern int target_021a2ba4;
unsigned short GetObjectAnimationCapacity(u8 *, int, int);
void SetControlVisibility(u8 *, int);
}

extern "C" void OpenFrameCopyConfirmation(u8 *scene,
                                                             u8 *button) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  *(int *)(scene + 0xfbcc) =
      GetObjectAnimationCapacity(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
  u8 *save = *owner;
  int frame = *(volatile int *)(scene + 0xfbd0);
  int object = target_021a2c64;
  unsigned needed = GetObjectAnimationCapacity(save, object, frame);
  bool enough = (needed <= GetFreeObjectTileCount(save)) ? 1 : 0;
  if (!enough) {
    PlaySoundEffect(scene + 0x2668, 3);
    ShowSelectionPromptMessage(scene, 0x100002, scene + 0x2618, 512);
    MemberCallbackRecord cb = target_02205524[78];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(scene, target_020bfc00, cb);
    return;
  }
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  ((Active *)(scene + 10108))->bit = 0;
  ((Active *)(scene + 10476))->bit = 0;
  ((Active *)(scene + 11580))->bit = 0;
  ((Active *)(scene + 11948))->bit = 0;
  ((Active *)(scene + 12316))->bit = 0;
  ((Active *)(scene + 12684))->bit = 1;
  ((Active *)(scene + 13052))->bit = 1;
  ((Active *)(scene + 13420))->bit = 0;
  SetControlVisibility(scene + 0x3160, 1);
  SetControlVisibility(scene + 0x32d0, 1);
  SetAnimationCallback(scene + 0x9ec8, 0, target_020bfc00);
  SetAnimationCallback(scene + 0xa280, 0, target_020bfc00);
  MoveWidgetToAbsolutePositionAlt(scene + 0xa918, 8, 0, 8, 4);
  MoveWidgetToAbsolutePositionAlt(scene + 0x35b0, 30, 23, 8, 4);
  {
    MemberCallbackRecord cb = target_02205524[77];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 12748) = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[76];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 13116) = cb;
  }
  scene[88] |= 128;
  RestartControlAnimation(scene + 56, 8);
  {
    MemberCallbackRecord cb = target_02205524[75];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
  }
}
