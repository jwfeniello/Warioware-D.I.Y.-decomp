/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveEditorRuleEarlier ov019_021e5250_usa_MoveEditorRuleEarlier
/* NAMES END */
#include "wwdiy/rule_editor.h"

// Moves the selected rule, rule item, win-condition group or win condition
// one place earlier, swapping it with its neighbour.
// It animates the button, starts a panel transition on the scene control
// (animation 12, then callback 114), shows a prompt, moves the list cursor to
// the neighbour and swaps the two entries in the game data. For a rule or a
// win-condition group it then slides previewPanel off the bottom, with a callback
// when the entry moved was in use.
extern "C" void MoveEditorRuleEarlier(u8 *editor,
                                                         u8 *widget) {
  EntryScratch pair;
  SavedRule savedRule;
  SavedWinConditionGroup savedGroup;
  u8 *scene;
  SavedRules *rules;
  u8 **currentGame;
  scene = editor;
  currentGame = &CurrentGame;
  rules = (SavedRules *)(*currentGame + GAME_RULES);
  ShowButtonStateAndPlaySound(scene, widget, 0, 1, 0);
  scene[SCENE_OFFSET(control.flags)] |= CONTROL_BUSY;
  RestartControlAnimation(scene + SCENE_OFFSET(control), 12);
  {
    MemberCallbackRecord callback =
        EDITOR_CALLBACK(114);
    callback.encodedThisAdjustment -= CONTROL_THIS_ADJUSTMENT;
    *(MemberCallbackRecord *)(scene + SCENE_OFFSET(control.onFinish)) = callback;
  }
  switch (editorMode(scene)) {
  case EDITOR_OBJECT_RULE: {
    SetPromptTextImmediate(scene, GetMessageString(Messages,
                                           selectedRule(scene) + 0x15000b));
    MoveDisplayObjectToObject(scene + RULE_CURSOR,
                    scene + SCENE_OFFSET(ruleButtons) + (selectedRule(scene) - 1) * SCENE_CONTROL_SIZE, 12, 4);
    SetEntryAnimation(scene + RULE_CURSOR, 0, 1);
    int wasEmpty = !IsObjectRuleSlotUsed((*currentGame), selectedObject(scene),
                                    selectedRule(scene));
    selectedRule(scene) -= 1;
    CopyRuleEntries(
        &savedRule,
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene)]);
    CopyRuleEntries(
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene)],
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene) + 1]);
    CopyRuleEntries(
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene) + 1],
        &savedRule);
    if (!wasEmpty) {
      MemberCallbackRecord callback =
          EDITOR_CALLBACK(115);
      callback.encodedThisAdjustment -= CONTROL_THIS_ADJUSTMENT;
      PositionEditorPanel(scene, callback);
    } else
      PositionEditorPanel(scene, NoCallback);
    break;
  }
  case EDITOR_RULE_ITEM: {
    MoveDisplayObjectToObject(scene + ITEM_CURSOR,
                    scene + SCENE_OFFSET(ruleItemButtons) + (selectedItem(scene) - 1) * SCENE_CONTROL_SIZE, 12, 4);
    SetEntryAnimation(scene + ITEM_CURSOR, 0, 1);
    selectedItem(scene) -= 1;
    if (selectedItem(scene) < FIRST_ACTION_ITEM) {
      SetPromptTextImmediate(scene, GetMessageString(Messages, 0x150003));
      pair.savedCondition = rules->objects[selectedObject(scene)]
                              .rules[selectedRule(scene)]
                              .conditions[selectedItem(scene)];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .conditions[selectedItem(scene)] =
          rules->objects[selectedObject(scene)]
              .rules[selectedRule(scene)]
              .conditions[selectedItem(scene) + 1];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .conditions[selectedItem(scene) + 1] = pair.savedCondition;
    } else {
      SetPromptTextImmediate(scene, GetMessageString(Messages, 0x150001));
      int item = selectedItem(scene);
      pair.savedAction = rules->objects[selectedObject(scene)]
                             .rules[selectedRule(scene)]
                             .actions[(item - FIRST_ACTION_ITEM)];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .actions[(item - FIRST_ACTION_ITEM)] = rules->objects[selectedObject(scene)]
                                     .rules[selectedRule(scene)]
                                     .actions[(item - FIRST_ACTION_ITEM) + 1];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .actions[(selectedItem(scene) - FIRST_ACTION_ITEM) + 1] = pair.savedAction;
    }
    break;
  }
  case EDITOR_WIN_GROUP: {
    SetPromptTextImmediate(scene, GetMessageString(Messages,
                                           selectedRule(scene) + 0x15002a));
    MoveDisplayObjectToObject(scene + RULE_CURSOR,
                    scene + SCENE_OFFSET(ruleButtons) + (selectedRule(scene) - 1) * SCENE_CONTROL_SIZE, 12, 4);
    SetEntryAnimation(scene + RULE_CURSOR, 0, 1);
    int wasEmpty = !IsWinConditionGroupUsed((*currentGame), selectedRule(scene));
    selectedRule(scene) -= 1;
    savedGroup = rules->winConditions[selectedRule(scene)];
    rules->winConditions[selectedRule(scene)] = rules->winConditions[selectedRule(scene) + 1];
    rules->winConditions[selectedRule(scene) + 1] = savedGroup;
    if (!wasEmpty) {
      MemberCallbackRecord callback =
          EDITOR_CALLBACK(248);
      callback.encodedThisAdjustment -= CONTROL_THIS_ADJUSTMENT;
      PositionEditorPanel(scene, callback);
    } else
      PositionEditorPanel(scene, NoCallback);
    break;
  }
  case EDITOR_WIN_CONDITION: {
    SetPromptTextImmediate(scene, GetMessageString(Messages, 0x150020));
    MoveDisplayObjectToObject(scene + ITEM_CURSOR,
                    scene + SCENE_OFFSET(ruleItemButtons) + (selectedItem(scene) - 1) * SCENE_CONTROL_SIZE, 12, 4);
    SetEntryAnimation(scene + ITEM_CURSOR, 0, 1);
    selectedItem(scene) -= 1;
    SavedWinCondition savedCondition =
        rules->winConditions[selectedRule(scene)].conditions[selectedItem(scene)];
    rules->winConditions[selectedRule(scene)].conditions[selectedItem(scene)] =
        rules->winConditions[selectedRule(scene)].conditions[selectedItem(scene) + 1];
    rules->winConditions[selectedRule(scene)].conditions[selectedItem(scene) + 1] =
        savedCondition;
    break;
  }
  }
}