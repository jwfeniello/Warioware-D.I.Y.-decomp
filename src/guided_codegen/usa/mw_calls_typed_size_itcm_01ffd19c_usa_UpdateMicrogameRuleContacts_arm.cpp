/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameRuleContacts itcm_01ffd19c_usa_UpdateMicrogameRuleContacts
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define TestMicrogameObjectOverlap target_01ff97f0
#define TestMicrogameObjectInRectangle target_01ff9a30
#define UpdateRuleContactEdge target_01ff96b8
extern "C" {
int TestMicrogameObjectOverlap(MicrogameObject *, u8 *game, MicrogameObject *, int),
    TestMicrogameObjectInRectangle(MicrogameObject *, u8 *game, int x1, int y1,
                                   int x2, int y2);
void UpdateRuleContactEdge(MicrogameObject *, int rule, int condition, int status);
}

// Updates the contact state (touching, touchStarted) of every contact
// condition of one rule, up to the first empty condition.
extern "C" void UpdateMicrogameRuleContacts(MicrogameRuntime *runtime,
                                            int objectIndex, int ruleIndex) {
  MicrogameObject *objects;
  int offset;
  MicrogameObject *current;
  int slot;
  RuleCondition *condition;
  RuleCondition *conditions;
  objects = runtime->objects;
  offset = objectIndex * sizeof(MicrogameObject);
  current = (MicrogameObject *)((u8 *)objects + offset);
  conditions = runtime->conditions[objectIndex][ruleIndex];
  for (slot = 0; slot < MICROGAME_RULE_ITEMS; ++slot) {
    condition = &conditions[slot];
    if (!condition->kind)
      break;
    if (condition->kind == CONDITION_CONTACT) {
      switch (condition->args[6]) {
      case CONTACT_OBJECT: {
        // A hit recorded in the object's hit flags also counts. The flags
        // are read at a byte offset: through the struct it compiles
        // differently.
        int other = condition->args[1];
        int hit = TestMicrogameObjectOverlap(current, runtime->game,
                                             &runtime->objects[other], 0) ||
                  ((*(u16 *)((u8 *)runtime + offset +
                             OFFSET_OF(MicrogameRuntime, objects[0].hitFlags)) >>
                    condition->args[1]) == 1);
        UpdateRuleContactEdge(current, ruleIndex, slot, hit);
        break;
      }
      case CONTACT_RECTANGLE:
        UpdateRuleContactEdge(current, ruleIndex, slot,
                              TestMicrogameObjectInRectangle(
                                  current, runtime->game, condition->args[2],
                                  condition->args[3], condition->args[4],
                                  condition->args[5]));
        break;
      }
    }
  }
}
