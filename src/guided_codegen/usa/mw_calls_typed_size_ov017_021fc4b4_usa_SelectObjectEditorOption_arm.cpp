/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectEditorOption ov017_021fc4b4_usa_SelectObjectEditorOption
#define SetEntryAnimation target_02011960
#define SquarePlusOne16 target_02031868
#define PlaySoundEffect target_02005ba4
#define GetFreeObjectTileCount target_0203135c
#define ClearObjectAnimationEntry target_0203039c
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define ResetAnimationIfActive target_0200e460
#define SetAnimationCallback target_0200ee5c
#define ShowSelectionPromptMessage target_02038ab8
#define SetObjectEditorOption target_02030fd8
#define CreateObjectAnimation target_0202ed94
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

extern "C" void SelectObjectEditorOption(u8 *s, u8 *button) {
  if (s[0xfbc0] == button[0xbc])
    return;
  s[0xfbc0] = button[0xbc];
  *(int *)(s + 0xfbcc) = SquarePlusOne16(s[0xfbc0]);
  SetEntryAnimation(s + 0x85d8, 0, button[0xbc]);
  short y = *(short *)(button + 0x16);
  short x = *(short *)(button + 0x14);
  *(short *)(s + 0x85ec) = x;
  *(short *)(s + 0x85ee) = y;
  SetEntryAnimation(s + 0xf108, 0, s[0xfbc0]);
  int value = button[0xbc];
  unsigned capacity = GetFreeObjectTileCount(*(u8 **)(target_021cad24 + 0xb2c));
  int available = capacity >= SquarePlusOne16(value);
  SetEntryAnimation(s + 0x8748, 0, available ? 0 : 2);
  PlaySoundEffect(s + 0x2668, 5);
}
