/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmObjectEditorOption ov017_021fc584_usa_ConfirmObjectEditorOption
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define SetObjectEditorOption target_02030fd8
#define CreateObjectAnimation target_0202ed94
#define SquarePlusOne16 target_02031868
#define GetFreeObjectTileCount target_0203135c
#define ClearObjectAnimationEntry target_0203039c
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define ResetAnimationIfActive target_0200e460
#define SetAnimationCallback target_0200ee5c
#define SetEntryAnimation target_02011960
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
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

extern "C" void ConfirmObjectEditorOption(u8 *scene,
                                                             u8 *control) {
  u8 *s = scene;
  u8 *button = control;
  int selected;
  u8 **game = &target_021cb850;
  unsigned capacity;
  selected = s[0xfbc0];
  capacity = GetFreeObjectTileCount(*game);
  int available = capacity >= SquarePlusOne16(selected);
  if (!available) {
    PlaySoundEffect(s + 0x2668, 3);
    ShowSelectionPromptMessage(s, 0x100003, s + 0x2618, 512);
    MemberCallbackRecord cb0 = target_02205524[31];
    cb0.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, target_020bfc00, cb0);
  } else {
    ActivateButtonAndPlaySound(s, button, 0, 1, 0);
    SetObjectEditorOption(*game, target_021a2c64, s[0xfbc0]);
    CreateObjectAnimation(*game, target_021a2c64, 0);
    *(int *)(s + 0x44) = 0;
    MemberCallbackRecord cb1 = target_02205524[65];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 148) = cb1;
    s[0x58] |= 128;
  }
}
