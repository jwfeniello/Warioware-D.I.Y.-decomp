/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveEditorRuleEarlier ov019_021e5250_usa_MoveEditorRuleEarlier
/* NAMES END */
// Moves the selected rule, rule item, win-condition group or win condition
// one place earlier, swapping it with its neighbour.
#include "wwdiy/rule_editor.h"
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
  ActivateButtonAndPlaySound(scene, widget, 0, 1, 0);
  scene[0x58] |= 0x80;
  RestartControlAnimation(scene + 0x38, 12);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(EditorCallbacks + 0x390);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0xec) = callback;
  }
  switch (editorMode(scene)) {
  case EDITOR_OBJECT_RULE: {
    SetPromptTextImmediate(scene, GetMessageString(Messages,
                                           selectedRule(scene) + 0x15000b));
    MoveSpriteToObjectPos(scene + 0x15158,
                    scene + 0x148b8 + (selectedRule(scene) - 1) * 0x170, 12, 4);
    SetEntryAnimation(scene + 0x15158, 0, 1);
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
          *(MemberCallbackRecord *)(EditorCallbacks + 0x398);
      callback.encodedThisAdjustment -= 112;
      PositionEditorPanel(scene, callback);
    } else
      PositionEditorPanel(scene, NoCallback);
    break;
  }
  case EDITOR_RULE_ITEM: {
    MoveSpriteToObjectPos(scene + 0x16650,
                    scene + 0x15510 + (selectedItem(scene) - 1) * 0x170, 12, 4);
    SetEntryAnimation(scene + 0x16650, 0, 1);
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
    MoveSpriteToObjectPos(scene + 0x15158,
                    scene + 0x148b8 + (selectedRule(scene) - 1) * 0x170, 12, 4);
    SetEntryAnimation(scene + 0x15158, 0, 1);
    int wasEmpty = !IsEditorRuleSet((*currentGame), selectedRule(scene));
    selectedRule(scene) -= 1;
    savedGroup = rules->winConditions[selectedRule(scene)];
    rules->winConditions[selectedRule(scene)] = rules->winConditions[selectedRule(scene) + 1];
    rules->winConditions[selectedRule(scene) + 1] = savedGroup;
    if (!wasEmpty) {
      MemberCallbackRecord callback =
          *(MemberCallbackRecord *)(EditorCallbacks + 0x7c0);
      callback.encodedThisAdjustment -= 112;
      PositionEditorPanel(scene, callback);
    } else
      PositionEditorPanel(scene, NoCallback);
    break;
  }
  case EDITOR_WIN_CONDITION: {
    SetPromptTextImmediate(scene, GetMessageString(Messages, 0x150020));
    MoveSpriteToObjectPos(scene + 0x16650,
                    scene + 0x15510 + (selectedItem(scene) - 1) * 0x170, 12, 4);
    SetEntryAnimation(scene + 0x16650, 0, 1);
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