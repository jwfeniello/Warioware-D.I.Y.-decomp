#include "src/guided_codegen/usa/rule_editor.h"
extern "C" void ov019_021e5250_usa_MoveEditorRuleEarlier(u8 *editor,
                                                         u8 *widget) {
  EntryScratch pair;
  Rule savedRule;
  ConditionRow savedConditionRow;
  u8 *scene;
  EditorRules *rules;
  u8 **currentGame;
  scene = editor;
  currentGame = &target_021cb850;
  rules = (EditorRules *)(*currentGame + 0xbb89);
  target_02037bd4(scene, widget, 0, 1, 0);
  scene[0x58] |= 0x80;
  target_0200f274(scene + 0x38, 12);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_0220b5e0 + 0x390);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0xec) = callback;
  }
  switch (editorMode(scene)) {
  case 1: { // Object rule
    target_02039814(scene, target_0200c3cc(target_021a2760,
                                           selectedRule(scene) + 0x15000b));
    target_0200f144(scene + 0x15158,
                    scene + 0x148b8 + (selectedRule(scene) - 1) * 0x170, 12, 4);
    target_02011960(scene + 0x15158, 0, 1);
    int wasEmpty = !target_02030a34((*currentGame), selectedObject(scene),
                                    selectedRule(scene));
    selectedRule(scene) -= 1;
    target_0202f5a8(
        &savedRule,
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene)]);
    target_0202f5a8(
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene)],
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene) + 1]);
    target_0202f5a8(
        &rules->objects[selectedObject(scene)].rules[selectedRule(scene) + 1],
        &savedRule);
    if (!wasEmpty) {
      MemberCallbackRecord callback =
          *(MemberCallbackRecord *)(target_0220b5e0 + 0x398);
      callback.encodedThisAdjustment -= 112;
      target_02204278(scene, callback);
    } else
      target_02204278(scene, target_020bfc00);
    break;
  }
  case 13: { // Trigger or action within an object rule
    target_0200f144(scene + 0x16650,
                    scene + 0x15510 + (selectedItem(scene) - 1) * 0x170, 12, 4);
    target_02011960(scene + 0x16650, 0, 1);
    selectedItem(scene) -= 1;
    if (selectedItem(scene) < 6) {
      target_02039814(scene, target_0200c3cc(target_021a2760, 0x150003));
      pair.savedTrigger = rules->objects[selectedObject(scene)]
                              .rules[selectedRule(scene)]
                              .triggers[selectedItem(scene)];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .triggers[selectedItem(scene)] =
          rules->objects[selectedObject(scene)]
              .rules[selectedRule(scene)]
              .triggers[selectedItem(scene) + 1];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .triggers[selectedItem(scene) + 1] = pair.savedTrigger;
    } else {
      target_02039814(scene, target_0200c3cc(target_021a2760, 0x150001));
      int item = selectedItem(scene);
      pair.savedAction = rules->objects[selectedObject(scene)]
                             .rules[selectedRule(scene)]
                             .actions[(item - 6)];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .actions[(item - 6)] = rules->objects[selectedObject(scene)]
                                     .rules[selectedRule(scene)]
                                     .actions[(item - 6) + 1];
      rules->objects[selectedObject(scene)]
          .rules[selectedRule(scene)]
          .actions[(selectedItem(scene) - 6) + 1] = pair.savedAction;
    }
    break;
  }
  case 64: { // Win-condition row
    target_02039814(scene, target_0200c3cc(target_021a2760,
                                           selectedRule(scene) + 0x15002a));
    target_0200f144(scene + 0x15158,
                    scene + 0x148b8 + (selectedRule(scene) - 1) * 0x170, 12, 4);
    target_02011960(scene + 0x15158, 0, 1);
    int wasEmpty = !target_02030ad8((*currentGame), selectedRule(scene));
    selectedRule(scene) -= 1;
    savedConditionRow = rules->rows[selectedRule(scene)];
    rules->rows[selectedRule(scene)] = rules->rows[selectedRule(scene) + 1];
    rules->rows[selectedRule(scene) + 1] = savedConditionRow;
    if (!wasEmpty) {
      MemberCallbackRecord callback =
          *(MemberCallbackRecord *)(target_0220b5e0 + 0x7c0);
      callback.encodedThisAdjustment -= 112;
      target_02204278(scene, callback);
    } else
      target_02204278(scene, target_020bfc00);
    break;
  }
  case 65: { // Single condition within a win-condition row
    target_02039814(scene, target_0200c3cc(target_021a2760, 0x150020));
    target_0200f144(scene + 0x16650,
                    scene + 0x15510 + (selectedItem(scene) - 1) * 0x170, 12, 4);
    target_02011960(scene + 0x16650, 0, 1);
    selectedItem(scene) -= 1;
    Element savedCondition =
        rules->rows[selectedRule(scene)].items[selectedItem(scene)];
    rules->rows[selectedRule(scene)].items[selectedItem(scene)] =
        rules->rows[selectedRule(scene)].items[selectedItem(scene) + 1];
    rules->rows[selectedRule(scene)].items[selectedItem(scene) + 1] =
        savedCondition;
    break;
  }
  }
}