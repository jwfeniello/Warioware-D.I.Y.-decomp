/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DuplicateSelectedRule ov019_021e608c_usa_CopyEditorRecordSlot
#define gMicrogameEditorCallbacks target_0220b5e0
#define gMessageBank target_021a2760
#define ShowBarTextThenDefault target_02039814
#define MoveDisplayObjectToObject target_0200f144
#define SetEntryAnimation target_02011960
#define PositionEditorPanel_02204278 target_02204278
#define GetMessageString target_0200c3cc
#define gSaveManagerHigh target_021cad24
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartMotionDelay target_0200f274
#define CopyRuleEntries target_0202f5a8
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
typedef int s32;
#include "wwdiy/microgame_editor.h"
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(u8 **)((u8 *)&gSaveManagerHigh + 0xb2c))
extern "C" {
extern int gSaveManagerHigh, gMessageBank;
extern MemberCallbackRecord gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
void ShowButtonStateAndPlaySound(MicrogameEditor *, void *, int, int, int), StartMotionDelay(EditorPanel *, int),
    ShowBarTextThenDefault(MicrogameEditor *, int), MoveDisplayObjectToObject(EditorControl *, void *, int, int),
    SetEntryAnimation(EditorControl *, int, int), CopyRuleEntries(u8 *, u8 *, int),
    PositionEditorPanel_02204278(MicrogameEditor *, MemberCallbackRecord);
int GetMessageString(void *, int);
}

/* Callback `index` of the table as a member of the scene control at 0x38
 * (the this adjustment is stored doubled: 112 = 2 x 0x38). */
#define CONTROL_THIS_ADJUSTMENT 112
/* Offset of the win-condition groups in the rule tables (SavedRules). */
#define WIN_GROUPS (GAME_WIN_CONDITIONS - GAME_RULES)

/* The "copy" button of the rule list: animates the button, starts a panel
 * transition (animation 12, then callback 234) and, in the rule list
 * (EDITOR_OBJECT_RULE), selects the next rule and copies the previous one
 * into it (prompt 0x150004 + rule), or in the win-condition groups
 * (EDITOR_WIN_GROUP) does the same with the next group (prompt 0x150021 +
 * group). The list cursor moves to the new entry, then previewPanel slides
 * off the bottom with callback 240 (rules) or 110 (groups). */
extern "C" void DuplicateSelectedRule(MicrogameEditor *editor,
                                     void *control) {

  s32 mode;
  u8 *object;

  s32 slotIndex;
  u8 *model;

  model = EDITED_GAME + GAME_RULES;
  ShowButtonStateAndPlaySound(editor, control, 0U, 1, 0);
  editor->control.flags = (u8)(editor->control.flags | CONTROL_BUSY);
  StartMotionDelay(&editor->control, 0xCU);
  {
    MemberCallbackRecord c = gMicrogameEditorCallbacks[234];
    c.encodedThisAdjustment -= CONTROL_THIS_ADJUSTMENT;
    *(MemberCallbackRecord *)&editor->control.onFinish = c;
  }
  mode = editor->state.current;
  switch (mode) {
  case EDITOR_OBJECT_RULE:
    ShowBarTextThenDefault(editor, (s32)GetMessageString(
                                &gMessageBank,
                                editor->rule + 0x150004));
    MoveDisplayObjectToObject(&editor->ruleButtons[6],
                    &editor->ruleButtons[editor->rule + 1],
                    0xCU, 4);
    SetEntryAnimation(&editor->ruleButtons[6], 0, 3);
    slotIndex = editor->rule + 1;
    editor->rule = slotIndex;
    object = (editor->object * GAME_RULES_PER_OBJECT) + model;
    CopyRuleEntries((u8 *)((slotIndex * GAME_RULE_SIZE) + object),
                    (u8 *)(((slotIndex - 1) * GAME_RULE_SIZE) + object), GAME_RULE_SIZE);
    {
      MemberCallbackRecord c = gMicrogameEditorCallbacks[240];
      c.encodedThisAdjustment -= CONTROL_THIS_ADJUSTMENT;
      PositionEditorPanel_02204278(editor, c);
    }
    return;
  case EDITOR_WIN_GROUP:
    ShowBarTextThenDefault(editor, (s32)GetMessageString(
                                &gMessageBank,
                                editor->rule + 0x150021));
    MoveDisplayObjectToObject(&editor->ruleButtons[6],
                    &editor->ruleButtons[editor->rule + 1],
                    0xCU, 4);
    SetEntryAnimation(&editor->ruleButtons[6], 0, 3);
    {
      /* Byte arithmetic from the rule tables; indexing
       * ((SavedRules *)model)->winConditions compiles differently. */
      int idx = ++editor->rule;
      *(SavedWinConditionGroup *)(model + idx * 6 + WIN_GROUPS) =
          *(SavedWinConditionGroup *)(model + (idx - 1) * 6 + WIN_GROUPS);
    }
    {
      MemberCallbackRecord c = gMicrogameEditorCallbacks[110];
      c.encodedThisAdjustment -= CONTROL_THIS_ADJUSTMENT;
      PositionEditorPanel_02204278(editor, c);
    }
    return;
  }
}
