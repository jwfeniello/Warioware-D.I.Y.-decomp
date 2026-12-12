/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorRecordButtons ov019_021fae68_usa_RefreshEditorRecordButtons
#define SetAnimationActive target_0200ee2c
#define gEditLock target_021a2c24
#define IsRuleConditionLocked target_02206530
#define IsRuleActionLocked target_022065a0
#define SetEntryAnimation target_02011960
#define IsFirstEmptyConditionItem target_02206328
#define IsFirstEmptyActionItem target_02206380
#define IsEditorRuleValueTwo target_02206610
#define IsEditorRuleConditionSet target_02206654
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern int gEditLock;   /* edit permission (EDIT_SESSION_LESSON in a lesson) */
void SetEntryAnimation(EditorControl *, int, int), SetAnimationActive(EditorControl *, int);
/* Probably CountRuleConditions / CountRuleActions (renames file). */
int target_0202dde8(u8 *rule), target_0202de40(u8 *rule);
/* Nonzero when the item is probably the first empty condition / action. */
int IsFirstEmptyConditionItem(MicrogameEditor *, int), IsFirstEmptyActionItem(MicrogameEditor *, int);
/* The lock tests return 1 when the part may NOT be edited. */
int IsRuleConditionLocked(MicrogameEditor *, int object, int rule, int condition),
    IsEditorRuleValueTwo(MicrogameEditor *, int, int, int),
    IsRuleActionLocked(MicrogameEditor *, int object, int rule, int action),
    IsEditorRuleConditionSet(MicrogameEditor *, int, int, int);
}
/* The game being edited; addressed from 021cad24 like the retail code. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define TOOLBAR(i) controls2AC8[i]
#define ITEM_CURSOR ruleItemButtons[12]

/* Updates the toolbar for the selected rule item (`item`; conditions 0-5,
 * actions 6-11). On the empty item after the last (IsFirstEmptyConditionItem
 * / IsFirstEmptyActionItem) only [8] is active. Otherwise, with the item's
 * lock test: [6] is active when it is not locked, [7] when it is, [8]
 * never; [19] when IsEditorRuleValueTwo / IsEditorRuleConditionSet holds,
 * or when not locked, not a lesson and the rule has other conditions
 * (actions); [20] when not locked, not a lesson and the item is not the
 * first; [21] the same when it is not the last; [22] never. Resets the
 * animations of [19] and the item cursor. */
extern "C" void RefreshEditorRecordButtons(MicrogameEditor *editor) {
  s32 canMoveActionLater;
  s32 canMoveActionEarlier;
  s32 canRemoveAction;
  s32 actionEditable;
  s32 canMoveLater;
  s32 canMoveEarlier;
  s32 canRemove;
  s32 editable;
  u8 *objectRules;
  u8 *rule;

  objectRules = (editor->object * GAME_RULES_PER_OBJECT) +
                (EDITED_GAME + GAME_RULES);
  rule = objectRules + editor->rule * GAME_RULE_SIZE;
  SetEntryAnimation(&editor->TOOLBAR(19), 0, 0);
  if ((s32)editor->item < EDITOR_FIRST_ACTION_ITEM) {
    if (IsFirstEmptyConditionItem(editor, editor->item) != 0) {
      SetAnimationActive(&editor->TOOLBAR(6), 0);
      SetAnimationActive(&editor->TOOLBAR(8), 1);
      SetAnimationActive(&editor->TOOLBAR(19), 0);
      SetAnimationActive(&editor->TOOLBAR(20), 0);
      SetAnimationActive(&editor->TOOLBAR(21), 0);
      SetAnimationActive(&editor->TOOLBAR(22), 0);
    } else {
      if (IsRuleConditionLocked(editor, editor->object, editor->rule, editor->item) == 0) {
        editable = 1;
      } else {
        editable = 0;
      }
      SetAnimationActive(&editor->TOOLBAR(6), editable);
      SetAnimationActive(
          &editor->TOOLBAR(7),
          IsRuleConditionLocked(editor, editor->object, editor->rule, editor->item));
      SetAnimationActive(&editor->TOOLBAR(8), 0);
      if ((IsEditorRuleValueTwo(editor, editor->object, editor->rule, editor->item) != 0) ||
          ((IsRuleConditionLocked(editor, editor->object, editor->rule, editor->item) == 0) &&
           (gEditLock != EDIT_SESSION_LESSON) && (target_0202dde8(rule) != 1))) {
        canRemove = 1;
      } else {
        canRemove = 0;
      }
      SetAnimationActive(&editor->TOOLBAR(19), canRemove);
      if ((IsRuleConditionLocked(editor, editor->object, editor->rule, editor->item) == 0) &&
          (gEditLock != EDIT_SESSION_LESSON) &&
          ((s32)editor->item >= 1)) {
        canMoveEarlier = 1;
      } else {
        canMoveEarlier = 0;
      }
      SetAnimationActive(&editor->TOOLBAR(20), canMoveEarlier);
      if ((IsRuleConditionLocked(editor, editor->object, editor->rule, editor->item) == 0) &&
          (gEditLock != EDIT_SESSION_LESSON) &&
          ((s32)editor->item <= (s32)(target_0202dde8(rule) - 2))) {
        canMoveLater = 1;
      } else {
        canMoveLater = 0;
      }
      SetAnimationActive(&editor->TOOLBAR(21), canMoveLater);
      SetAnimationActive(&editor->TOOLBAR(22), 0);
    }
  } else if (IsFirstEmptyActionItem(editor, editor->item) != 0) {
    SetAnimationActive(&editor->TOOLBAR(6), 0);
    SetAnimationActive(&editor->TOOLBAR(8), 1);
    SetAnimationActive(&editor->TOOLBAR(19), 0);
    SetAnimationActive(&editor->TOOLBAR(20), 0);
    SetAnimationActive(&editor->TOOLBAR(21), 0);
    SetAnimationActive(&editor->TOOLBAR(22), 0);
  } else {
    if (IsRuleActionLocked(editor, (s32)editor->object, (s32)editor->rule,
                                          editor->item - EDITOR_FIRST_ACTION_ITEM) == 0) {
      actionEditable = 1;
    } else {
      actionEditable = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(6), actionEditable);
    SetAnimationActive(
        &editor->TOOLBAR(7),
        IsRuleActionLocked(editor, (s32)editor->object, (s32)editor->rule,
                                          editor->item - EDITOR_FIRST_ACTION_ITEM));
    SetAnimationActive(&editor->TOOLBAR(8), 0);
    if ((IsEditorRuleConditionSet(editor, editor->object, editor->rule,
                                  (editor->item - EDITOR_FIRST_ACTION_ITEM)) != 0) ||
        ((IsRuleActionLocked(editor, (s32)editor->object, (s32)editor->rule,
                                            editor->item - EDITOR_FIRST_ACTION_ITEM) == 0) &&
         (gEditLock != EDIT_SESSION_LESSON) && (target_0202de40(rule) != 1))) {
      canRemoveAction = 1;
    } else {
      canRemoveAction = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(19), canRemoveAction);
    if ((IsRuleActionLocked(editor, (s32)editor->object, (s32)editor->rule,
                                           editor->item - EDITOR_FIRST_ACTION_ITEM) == 0) &&
        (gEditLock != EDIT_SESSION_LESSON) &&
        ((s32)(editor->item - EDITOR_FIRST_ACTION_ITEM) >= 1)) {
      canMoveActionEarlier = 1;
    } else {
      canMoveActionEarlier = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(20), canMoveActionEarlier);
    if ((IsRuleActionLocked(editor, (s32)editor->object, (s32)editor->rule,
                                           editor->item - EDITOR_FIRST_ACTION_ITEM) == 0) &&
        (gEditLock != EDIT_SESSION_LESSON) &&
        ((s32)(editor->item - EDITOR_FIRST_ACTION_ITEM) <=
         (s32)(target_0202de40(rule) - 2))) {
      canMoveActionLater = 1;
    } else {
      canMoveActionLater = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(21), canMoveActionLater);
    SetAnimationActive(&editor->TOOLBAR(22), 0);
  }
  SetEntryAnimation(&editor->ITEM_CURSOR, 0, 0);
}
