/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckMicrogameRuleTriggers itcm_01ffb500_usa_CheckMicrogameRuleTriggers
/* NAMES END */
// Returns whether every condition of one rule of an object holds this tick.
#include "wwdiy/microgame.h"

// The object's fields are reached through `base`, its address less the
// offset of `objects`, so that offset folds into each access as in retail.
#define OBJECT ((MicrogameObject *)(base + OFFSET_OF(MicrogameRuntime, objects)))
// Likewise for this rule's row of a per-rule table: `row` is `base` advanced
// by the rule index times the row size.
#define ROW(row, table) (row + OFFSET_OF(MicrogameRuntime, objects[0].table))

#define UpdateMicrogameRuleContacts target_01ffd19c
#define _s32_div_f target_020b3f68
extern "C" {
void UpdateMicrogameRuleContacts(MicrogameRuntime *, int object, int rule);
int _s32_div_f(int, int);
}

extern "C" int CheckMicrogameRuleTriggers(MicrogameRuntime *runtime,
                                                            int firstTick,
                                                            int objectIndex,
                                                            int ruleIndex) {
  int slot;
  RuleCondition *condition;
  u8 *base;
  u8 *contactRow;
  u8 *delayRow;
  RuleCondition *conditions;
  int passed;
  conditions = runtime->conditions[objectIndex][ruleIndex];
  if (!conditions->kind)
    return 0;
  UpdateMicrogameRuleContacts(runtime, objectIndex, ruleIndex);
  base = (u8 *)runtime + objectIndex * sizeof(MicrogameObject);
  delayRow = base + ruleIndex * sizeof(OBJECT->randomDelay[0]);
  contactRow = base + ruleIndex * sizeof(OBJECT->touching[0]);
  passed = 0;
  for (slot = 0; slot < 6; ++slot) {
    condition = &conditions[slot];
    switch (condition->kind) {

    case CONDITION_TOUCH:
      if (!firstTick)
        return 0;
      switch (condition->args[0]) {
      case 0:
        if (!OBJECT->tapped)
          return 0;
        break;
      case 1:
        if (!runtime->screenTouched)
          return 0;
        break;
      }
      break;
    case CONDITION_TIME: {
      int now = _s32_div_f(runtime->time * 2, 15) / 4096;
      switch (condition->args[0]) {
      case 0: {
        // A fixed beat, capped to the length of the microgame.
        int when = condition->args[1];
        switch (runtime->game[GAME_LENGTH_SETTING]) {
        case 0:
          if (when > 32)
            when = 32;
          break;
        case 1:
          if (when > 64)
            when = 64;
          break;
        }
        if (when <= runtime->beat)
          return 0;
        if (when > now)
          return 0;
        break;
      }
      case 1: {
        int when = *(int *)(ROW(delayRow + slot * 4, randomDelay));
        if (when <= runtime->beat)
          return 0;
        if (when > now)
          return 0;
        break;
      }
      }
      break;
    }
    case CONDITION_CONTACT:
      switch (condition->args[0]) {
      case 0:
        if (!ROW(contactRow + slot, touchStarted)[0])
          return 0;
        break;
      case 1:
        if (!ROW(contactRow + slot, touching)[0])
          return 0;
        break;
      }
      break;
    case CONDITION_SWITCH:
      if (condition->args[0] != -1) {
        switch (condition->args[1]) {
        case 0:  // turned on this tick
          if (!runtime->objects[condition->args[0]].switchOn)
            return 0;
          if (runtime->objects[condition->args[0]].previousSwitch)
            return 0;
          break;
        case 1:  // on
          if (!runtime->objects[condition->args[0]].switchOn)
            return 0;
          break;
        case 2:  // turned off this tick
          if (runtime->objects[condition->args[0]].switchOn)
            return 0;
          if (!runtime->objects[condition->args[0]].previousSwitch)
            return 0;
          break;
        case 3:  // off
          if (runtime->objects[condition->args[0]].switchOn)
            return 0;
          break;
        }
      }
      break;
    case CONDITION_ANIMATION:
      switch (condition->args[0]) {
      case 0:
        if (OBJECT->art != condition->args[1])
          return 0;
        break;
      case 1:
        if (!OBJECT->animationEnded)
          return 0;
        break;
      }
      break;
    case CONDITION_OUTCOME:
      switch (condition->args[0]) {
      case 0:
        if (!runtime->wonThisTick)
          return 0;
        break;
      case 1:
        if (!runtime->lostThisTick)
          return 0;
        break;
      case 2:
        if (!runtime->won)
          return 0;
        break;
      case 3:
        if (!runtime->lost)
          return 0;
        break;
      case 4:
        if (runtime->won)
          return 0;
        break;
      case 5:
        if (runtime->lost)
          return 0;
        break;
      }
      break;
    default:
      return passed;
    }
    passed = 1;
  }
  return 1;
}
