/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveRuleCondition main_0202dc20_usa_RemoveRuleTrigger
#define WriteRuleBits target_0202d610
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
#include "wwdiy/microgame.h"

extern "C" {
int ReadRuleBits(const u8 *, int, int), ClampUnsigned_0202dcec(int, int, int);
void WriteRuleBits(u8 *, int, int, unsigned);
void target_0209561c(u8 *destination, int value, int size);  // probably MI_CpuFill8
}

// Removes condition `index` of a packed rule: the later conditions move up
// and the freed slots at the end are cleared. A condition with a lesson
// state (RULE_LOCK_*) stays in place and is only disabled.
extern "C" void RemoveRuleCondition(SavedRule *rule, int index) {
  if (index < 0 || index >= 6)
    return;
  u8 *condition = rule->conditions[index].bits;
  if (ClampUnsigned_0202dcec(ReadRuleBits(condition, RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH),
                             RULE_LOCK_NONE, RULE_LOCK_OPEN)) {
    WriteRuleBits(condition, RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH, RULE_LOCK_DISABLED);
    return;
  }
  for (; index < 5; index++) {
    rule->conditions[index] = rule->conditions[index + 1];
  }
  for (; index < 6; index++) {
    target_0209561c(rule->conditions[index].bits, 0, GAME_CONDITION_SIZE);
    WriteRuleBits(rule->conditions[index].bits, RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
  }
}
