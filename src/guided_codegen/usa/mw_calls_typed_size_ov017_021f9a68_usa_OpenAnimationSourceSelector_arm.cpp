/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSourceSelector ov017_021f9a68_usa_OpenAnimationSourceSelector
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define SeekControlAnimationToEnd target_0200e360
#define IsObjectSlotUsed target_02030964
#define ShowAnimationSourcePrompt target_021fdb5c
#define RefreshObjectSlotIcons target_021fdf0c
#define UpdateSecondaryControlPair target_021fe008
#define RefreshObjectAnimationPreviews target_021fe09c
#define LoadAnimationSourceScreen target_021fe200
#define RefreshEditorObjectSlotList target_021fe8a8
#define OpenAnimationSourcePanel target_021fe98c
#define ArrangeEditorFramePreviews target_021fe9f0
#define EnableButtonAndRefresh target_0200e47c
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ba4, target_021a2c64;
extern u8 target_021cad24[], target_020c94f4[];
extern MemberCallbackRecord target_02205524[];
int IsObjectSlotUsed(u8 *, int);
void ShowAnimationSourcePrompt(u8 *), RefreshObjectSlotIcons(u8 *), UpdateSecondaryControlPair(u8 *),
    RefreshObjectAnimationPreviews(u8 *), LoadAnimationSourceScreen(u8 *), RefreshEditorObjectSlotList(u8 *),
    OpenAnimationSourcePanel(u8 *), ArrangeEditorFramePreviews(u8 *), SeekControlAnimationToEnd(u8 *),
    SetControlVisibility(u8 *, int), CloseControlIfOpen(u8 *), EnableButtonAndRefresh(u8 *),
    SetAnimationActive(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    SetModeIfChanged(u8 *, int), SetEntryAnimation(u8 *, int, int),
    ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" void OpenAnimationSourceSelector(u8 *s) {
  s[0x58] &= ~128;
  int find = target_021a2ba4 == -1;
  if (find) {
    for (int i = 0; i < 15; i++)
      if (IsObjectSlotUsed(*(u8 **)(target_021cad24 + 0xb2c), i) &&
          target_021a2c64 != i) {
        target_021a2ba4 = i;
        break;
      }
  }
  ShowAnimationSourcePrompt(s);
  RefreshObjectSlotIcons(s);
  UpdateSecondaryControlPair(s);
  RefreshObjectAnimationPreviews(s);
  LoadAnimationSourceScreen(s);
  RefreshEditorObjectSlotList(s);
  if (find)
    OpenAnimationSourcePanel(s);
  ArrangeEditorFramePreviews(s);
  SeekControlAnimationToEnd(s + 0xc84);
  SetControlVisibility(s + 0x3160, target_021a2ba4 != -1);
  SetControlVisibility(s + 0x32d0, 1);
  CloseControlIfOpen(s + 10064);
  CloseControlIfOpen(s + 10432);
  CloseControlIfOpen(s + 10800);
  CloseControlIfOpen(s + 11168);
  CloseControlIfOpen(s + 11904);
  CloseControlIfOpen(s + 12272);
  EnableButtonAndRefresh(s + 0x3160);
  SetAnimationActive(s + 0x32d0, 1);
  CloseControlIfOpen(s + 0x3440);
  MoveWidgetToAbsolutePositionAlt(s + 0xa918, 72, 0, 8, 4);
  SeekControlAnimationToEnd(s + 0xa918);
  SetControlVisibility(s + 9848, 1);
  SetControlVisibility(s + 13744, 0);
  SetControlVisibility(s + 26472, 1);
  SetControlVisibility(s + 35368, 0);
  SetControlVisibility(s + 44976, 0);
  SetControlVisibility(s + 61488, 0);
  SetModeIfChanged(s + 0x22e4, GetMessageString(gMessageBank, 0x110001));
  SetEntryAnimation(s + 0x3160, 0, 0);
  MemberCallbackRecord cb0 = target_02205524[70];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 12748) = cb0;
  MemberCallbackRecord cb1 = target_02205524[51];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 13116) = cb1;
  if (*(int *)(target_020c94f4 + 12))
    ShowControlWithParams(s + 0xf7d8, 1, 16, 1, 1);
}
