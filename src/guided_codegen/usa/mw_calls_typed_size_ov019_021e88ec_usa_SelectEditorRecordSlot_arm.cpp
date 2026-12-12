/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorRecordSlot ov019_021e88ec_usa_SelectEditorRecordSlot
#define PositionEditorPanel_02204278 target_02204278
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorRuleSet target_02030ad8
#define IsEditorFeatureUnlocked target_022063dc
#define IsEditorModeAvailable target_02206698
#define CopyEditorRecordToSlot target_021fd4e8
#define HideEditorPanelWithMotion target_02039864
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorSlotButtons target_021fccf0
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern MemberCallbackRecord target_0220b5e0[], target_020bfc00;
int IsObjectRuleSlotUsed(u8 *, int, int), IsEditorRuleSet(u8 *, int),
    IsEditorFeatureUnlocked(u8 *), IsEditorModeAvailable(u8 *);
void CopyEditorRecordToSlot(u8 *), HideEditorPanelWithMotion(u8 *), SetControlVisibility(u8 *, int),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    PositionEditorPanel_02204278(u8 *, MemberCallbackRecord), RefreshObjectSlotEditButtons(u8 *),
    RefreshEditorSlotButtons(u8 *), PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}

extern "C" void SelectEditorRecordSlot(u8 *editor,
                                                          u8 *widget) {
  if ((*(int *)(editor + 178028)) == widget[188])
    return;
  int empty = 0;
  switch ((*(int *)(editor + 177968))) {
  case 1:
    if (!IsObjectRuleSlotUsed(*(u8 **)(target_021cad24 + 0xb2c),
                         (*(int *)(editor + 178024)), widget[188]))
      empty = 1;
    break;
  case 64:
    if (!IsEditorRuleSet(*(u8 **)(target_021cad24 + 0xb2c), widget[188]))
      empty = 1;
    break;
  }
  switch ((*(int *)(editor + 177968))) {
  case 1:
    if (IsEditorFeatureUnlocked(editor) && empty)
      return;
    break;
  case 64:
    if (IsEditorModeAvailable(editor) && empty)
      return;
    break;
  }
  (*(int *)(editor + 178028)) = widget[188];
  CopyEditorRecordToSlot(editor);
  HideEditorPanelWithMotion(editor);
  SetControlVisibility(editor + 0x15158, 1);
  MoveSpriteToObjectPos(editor + 0x15158, widget, 8, 4);
  switch ((*(int *)(editor + 177968))) {
  case 1:
    if (!empty) {
      MemberCallbackRecord c = target_0220b5e0[99];
      c.encodedThisAdjustment -= 112;
      PositionEditorPanel_02204278(editor, c);
    } else
      PositionEditorPanel_02204278(editor, target_020bfc00);
    break;
  case 64:
    if (!empty) {
      MemberCallbackRecord c = target_0220b5e0[98];
      c.encodedThisAdjustment -= 112;
      PositionEditorPanel_02204278(editor, c);
    } else
      PositionEditorPanel_02204278(editor, target_020bfc00);
    break;
  }
  switch ((*(int *)(editor + 177968))) {
  case 1:
    RefreshObjectSlotEditButtons(editor);
    break;
  case 64:
    RefreshEditorSlotButtons(editor);
    break;
  }
  PlaySoundEffect(editor + 0x29d8, 14);
  ResetEditorIdleTimer(editor);
}
