/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseObjectNameEditor ov017_021fc2f0_usa_CloseObjectNameEditor
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define ClearObjectAnimationEntry target_0203039c
#define RestartControlAnimation target_0200f274
#define ResetAnimationIfActive target_0200e460
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define SetObjectEditorOption target_02030fd8
#define CreateObjectAnimation target_0202ed94
#define SquarePlusOne16 target_02031868
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c64, target_021a2ba0, target_021a2c68;
extern u8 *target_021cb850;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_02205524[];
void ClearObjectAnimationEntry(u8 *, int, int), RestartControlAnimation(u8 *, int),
    SetAnimationActive(u8 *, int), ResetAnimationIfActive(u8 *),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    SetEntryAnimation(u8 *, int, int), PlaySoundEffect(u8 *, int),
    ShowSelectionPromptMessage(u8 *, int, u8 *, int), SetObjectEditorOption(u8 *, int, int),
    CreateObjectAnimation(u8 *, int, int);
unsigned SquarePlusOne16(unsigned), GetFreeObjectTileCount(u8 *);
}

extern "C" void CloseObjectNameEditor(u8 *s) {
  ClearObjectAnimationEntry(*(u8 **)(target_021cad24 + 0xb2c), target_021a2c64,
                  target_021a2ba0);
  *(MemberCallbackRecord *)(s + 0xfc34) = target_020bfc00;
  RestartControlAnimation(s + 0xfbd8, 8);
  if (!target_021a2c68) {
    MemberCallbackRecord cb0 = target_02205524[34];
    cb0.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 64652) = cb0;
  } else {
    MemberCallbackRecord cb1 = target_02205524[33];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 64652) = cb1;
    SetAnimationActive(s + 0x1a808, 0);
    SetAnimationActive(s + 0x2a30, 0);
    ResetAnimationIfActive(s + 0x2a30);
    SetAnimationActive(s + 0x2a30, 1);
  }
  SetAnimationCallback(s + 0xc84, 0, target_020bfc00);
  SetAnimationCallback(s + 0xa280, 0, target_020bfc00);
}
