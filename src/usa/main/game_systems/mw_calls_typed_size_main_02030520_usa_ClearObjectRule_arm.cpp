/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearObjectRule main_02030520_usa_ClearObjectRule
#define WriteRuleBits target_0202d610
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int IsObjectRuleSlotUsed(u8 *, int, int), CountActiveMicrogameObjects(u8 *);
void WriteRuleBits(u8 *, int, int, int);
}

// Empties rule `rule` of object `obj`: every condition and action kind is
// set to 0. Clearing the start rule (rule 0) also takes the object out of
// the object order (GAME_OBJECT_ORDER). Does nothing if the rule has no
// actions.
extern "C" void ClearObjectRule(u8 *game, int obj, int rule) {
  if (obj < 0 || obj >= MICROGAME_OBJECTS || rule < 0 || rule >= MICROGAME_RULES)
    return;
  if (!IsObjectRuleSlotUsed(game, obj, rule))
    return;
  if (rule == 0) {
    int i;
    int count = CountActiveMicrogameObjects(game);
    for (i = 0; i < count; i++) {
      if (obj == *(signed char *)(game + i + GAME_OBJECT_ORDER))
        break;
    }
    for (; i < count - 1; i++)
      *(signed char *)(game + i + GAME_OBJECT_ORDER) =
          *((signed char *)(game + i + GAME_OBJECT_ORDER) + (int)1);
  }
  for (int i = 0; i < MICROGAME_RULE_ITEMS; i++)
    WriteRuleBits(game + GAME_RULES + obj * GAME_RULES_PER_OBJECT + rule * GAME_RULE_SIZE +
                      i * GAME_CONDITION_SIZE,
                  RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
  for (int i = 0; i < MICROGAME_RULE_ITEMS; i++)
    WriteRuleBits(game + GAME_RULES + OFFSET_OF(SavedRule, actions) + obj * GAME_RULES_PER_OBJECT + rule * GAME_RULE_SIZE +
                      i * GAME_ACTION_SIZE,
                  RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
}
