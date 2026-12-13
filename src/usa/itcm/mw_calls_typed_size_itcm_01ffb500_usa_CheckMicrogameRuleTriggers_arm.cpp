/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckMicrogameRuleTriggers itcm_01ffb500_usa_CheckMicrogameRuleTriggers
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// The object's fields are reached through `base`, its address less the
// offset of `objects` (MICROGAME_SHIFTED_OBJECT), as in retail.
#define OBJECT MICROGAME_SHIFTED_OBJECT(base)
// Likewise for this rule's row of a per-rule table: `row` is `base` advanced
// by the rule index times the row size.
#define ROW(row, table) (row + OFFSET_OF(MicrogameRuntime, objects[0].table))

#define UpdateMicrogameRuleContacts target_01ffd19c
#define _s32_div_f target_020b3f68
extern "C" {
void UpdateMicrogameRuleContacts(MicrogameRuntime *, int object, int rule);
int _s32_div_f(int, int);
}

// Returns whether every condition of one rule of an object holds this tick:
// 1 if all conditions up to the first CONDITION_NONE hold and there is at
// least one. Contacts are updated first. Touch conditions only count on the
// first tick of a frame.
extern "C" int CheckMicrogameRuleTriggers(MicrogameRuntime *runtime,
                                          int firstTick, int objectIndex,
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
  for (slot = 0; slot < MICROGAME_RULE_ITEMS; ++slot) {
    condition = &conditions[slot];
    switch (condition->kind) {

    case CONDITION_TOUCH:
      if (!firstTick)
        return 0;
      switch (condition->args[0]) {
      case TOUCH_OBJECT:
        if (!OBJECT->tapped)
          return 0;
        break;
      case TOUCH_SCREEN:
        if (!runtime->screenTouched)
          return 0;
        break;
      }
      break;
    case CONDITION_TIME: {
      // Holds on the tick in which the step counter reaches `when`:
      // runtime->beat is still the step of the previous tick.
      int now = _s32_div_f(runtime->time * 2, 15) / MICROGAME_TICK;
      switch (condition->args[0]) {
      case TIME_AT_STEP: {
        // A fixed step, capped to the length of the microgame.
        int when = condition->args[1];
        switch (runtime->game[GAME_LENGTH_SETTING]) {
        case MICROGAME_LENGTH_SHORT:
          if (when > MICROGAME_SHORT_STEPS)
            when = MICROGAME_SHORT_STEPS;
          break;
        case MICROGAME_LENGTH_LONG:
          if (when > MICROGAME_LONG_STEPS)
            when = MICROGAME_LONG_STEPS;
          break;
        }
        if (when <= runtime->beat)
          return 0;
        if (when > now)
          return 0;
        break;
      }
      case TIME_RANDOM_STEP: {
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
      case CONTACT_STARTED:
        if (!ROW(contactRow + slot, touchStarted)[0])
          return 0;
        break;
      case CONTACT_TOUCHING:
        if (!ROW(contactRow + slot, touching)[0])
          return 0;
        break;
      }
      break;
    case CONDITION_SWITCH:
      if (condition->args[0] != -1) {
        switch (condition->args[1]) {
        case SWITCH_TURNED_ON:
          if (!runtime->objects[condition->args[0]].switchOn)
            return 0;
          if (runtime->objects[condition->args[0]].previousSwitch)
            return 0;
          break;
        case SWITCH_IS_ON:
          if (!runtime->objects[condition->args[0]].switchOn)
            return 0;
          break;
        case SWITCH_TURNED_OFF:
          if (runtime->objects[condition->args[0]].switchOn)
            return 0;
          if (!runtime->objects[condition->args[0]].previousSwitch)
            return 0;
          break;
        case SWITCH_IS_OFF:
          if (runtime->objects[condition->args[0]].switchOn)
            return 0;
          break;
        }
      }
      break;
    case CONDITION_ANIMATION:
      switch (condition->args[0]) {
      case ANIMATION_IS_ART:
        if (OBJECT->art != condition->args[1])
          return 0;
        break;
      case ANIMATION_ENDED:
        if (!OBJECT->animationEnded)
          return 0;
        break;
      }
      break;
    case CONDITION_OUTCOME:
      switch (condition->args[0]) {
      case OUTCOME_WON_NOW:
        if (!runtime->wonThisTick)
          return 0;
        break;
      case OUTCOME_LOST_NOW:
        if (!runtime->lostThisTick)
          return 0;
        break;
      case OUTCOME_WON:
        if (!runtime->won)
          return 0;
        break;
      case OUTCOME_LOST:
        if (!runtime->lost)
          return 0;
        break;
      case OUTCOME_NOT_WON:
        if (runtime->won)
          return 0;
        break;
      case OUTCOME_NOT_LOST:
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
