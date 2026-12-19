/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorRecordSlot ov019_021e88ec_usa_SelectEditorRecordSlot
#define PositionEditorPanel_02204278 target_02204278
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define IsNewRuleLocked target_022063dc
#define IsWinConditionsLocked target_02206698
#define LoadEditingRule target_021fd4e8
#define gSaveManagerHigh target_021cad24
#define IsObjectRuleSlotUsed target_02030a34
#define IsWinConditionGroupUsed target_02030ad8
#define ReturnMessageBar target_02039864
#define SetControlVisibility target_0200ea20
#define MoveDisplayObjectToObject target_0200f144
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshWinGroupToolbar target_021fccf0
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord gMicrogameEditorCallbacks[], gNoCallback;
int IsObjectRuleSlotUsed(u8 *game, int object, int rule), IsWinConditionGroupUsed(u8 *game, int group),
    IsNewRuleLocked(MicrogameEditor *), IsWinConditionsLocked(MicrogameEditor *);
void LoadEditingRule(MicrogameEditor *), ReturnMessageBar(MicrogameEditor *),
    SetControlVisibility(EditorControl *, int), MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int),
    PositionEditorPanel_02204278(MicrogameEditor *, MemberCallbackRecord),
    RefreshObjectSlotEditButtons(MicrogameEditor *), RefreshWinGroupToolbar(MicrogameEditor *),
    PlaySoundEffect(void *, int), ResetEditorIdleTimer(MicrogameEditor *);
}

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame); addressed
 * from data_021cad24 as in the retail relocations. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
/* The cursor of the rule list. */
#define RULE_CURSOR ruleButtons[6]

/* Touch handler of a rule button (EDITOR_OBJECT_RULE) or win-condition
 * group button (EDITOR_WIN_GROUP); the button's id is the rule or group.
 * An empty slot is refused while adding is locked (IsNewRuleLocked
 * for rules, IsWinConditionsLocked for groups; both return 1 when locked).
 * Otherwise selects it, loads it into editingRule and editingWinGroup
 * (LoadEditingRule), hides the panel, moves the rule cursor to the
 * button and slides the set-up panel off, with callback 99 (rule) or 98
 * (group) to run when it arrives, or none for an empty slot. Refreshes the
 * buttons, plays sound 14 and resets the idle timer. */
extern "C" void SelectEditorRecordSlot(MicrogameEditor *editor,
                                       EditorControl *button) {
  if (editor->rule == button->id)
    return;
  int empty = 0;
  switch (editor->state.current) {
  case EDITOR_OBJECT_RULE:
    if (!IsObjectRuleSlotUsed(EDITED_GAME, editor->object, button->id))
      empty = 1;
    break;
  case EDITOR_WIN_GROUP:
    if (!IsWinConditionGroupUsed(EDITED_GAME, button->id))
      empty = 1;
    break;
  }
  switch (editor->state.current) {
  case EDITOR_OBJECT_RULE:
    if (IsNewRuleLocked(editor) && empty)
      return;
    break;
  case EDITOR_WIN_GROUP:
    if (IsWinConditionsLocked(editor) && empty)
      return;
    break;
  }
  editor->rule = button->id;
  LoadEditingRule(editor);
  ReturnMessageBar(editor);
  SetControlVisibility(&editor->RULE_CURSOR, 1);
  MoveDisplayObjectToObject(&editor->RULE_CURSOR, button, 8, 4);
  switch (editor->state.current) {
  case EDITOR_OBJECT_RULE:
    if (!empty) {
      MemberCallbackRecord c = gMicrogameEditorCallbacks[99];
      c.encodedThisAdjustment -= 112;
      PositionEditorPanel_02204278(editor, c);
    } else
      PositionEditorPanel_02204278(editor, gNoCallback);
    break;
  case EDITOR_WIN_GROUP:
    if (!empty) {
      MemberCallbackRecord c = gMicrogameEditorCallbacks[98];
      c.encodedThisAdjustment -= 112;
      PositionEditorPanel_02204278(editor, c);
    } else
      PositionEditorPanel_02204278(editor, gNoCallback);
    break;
  }
  switch (editor->state.current) {
  case EDITOR_OBJECT_RULE:
    RefreshObjectSlotEditButtons(editor);
    break;
  case EDITOR_WIN_GROUP:
    RefreshWinGroupToolbar(editor);
    break;
  }
  PlaySoundEffect(editor->soundEffects, 14);
  ResetEditorIdleTimer(editor);
}
