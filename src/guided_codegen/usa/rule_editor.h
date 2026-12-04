#ifndef WARIODIY_RULE_EDITOR_H
#define WARIODIY_RULE_EDITOR_H
#include "src/guided_codegen/usa/prompt_positions.h"
struct Trigger {
  u8 bytes[8];
};
struct Action {
  u8 bytes[12];
};
struct Rule {
  Trigger triggers[6];
  Action actions[6];
};
struct ObjectRules {
  Rule rules[6];
};
struct Element {
  u8 value;
};
struct ConditionRow {
  Element items[6];
};
struct EditorRules {
  ObjectRules objects[15];
  ConditionRow rows[6];
};
extern "C" {
extern u8 *target_021cb850;
extern u8 target_0220b5e0[];
void target_0200f274(u8 *, int), target_02039814(u8 *, int),
    target_0200f144(u8 *, u8 *, int, int), target_02011960(u8 *, int, int),
    target_02204278(u8 *, MemberCallbackRecord);
int target_02030a34(u8 *, int, int), target_02030ad8(u8 *, int);
}
struct EntryScratch {
  Trigger savedTrigger;
  Action savedAction;
};
extern "C" Rule *target_0202f5a8(Rule *, const Rule *);
static inline int &editorMode(u8 *scene) { return *(int *)(scene + 0x2b730); }
static inline int &selectedObject(u8 *scene) {
  return *(int *)(scene + 0x2b768);
}
static inline int &selectedRule(u8 *scene) { return *(int *)(scene + 0x2b76c); }
static inline int &selectedItem(u8 *scene) { return *(int *)(scene + 0x2b808); }
#endif
