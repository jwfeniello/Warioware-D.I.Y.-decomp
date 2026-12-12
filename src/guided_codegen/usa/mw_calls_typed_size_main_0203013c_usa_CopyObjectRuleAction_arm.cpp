/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyObjectRuleAction main_0203013c_usa_CopyObjectRuleAction
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int IsObjectSlotUsed(u8 *, int), IsObjectRuleSlotUsed(u8 *, int, int);
}
// A saved game up to its packed rules.
struct GameRules {
  u8 bytes[GAME_RULES];
  SavedObjectRules objects[MICROGAME_OBJECTS];
};

// Copies action `action` of rule `rule` of object `src` in the game `from`
// to the same action of object `dst` in `game`. Both objects must have art
// in `game`, and the rule must have actions in `from`. Returns 1 when
// copied.
extern "C" int CopyObjectRuleAction(u8 *game, u8 *from, int src, int dst, int rule,
                                    int action) {
  if (!from)
    return 0;
  if (src < 0 || src >= MICROGAME_OBJECTS)
    return 0;
  if (dst < 0 || dst >= MICROGAME_OBJECTS)
    return 0;
  if (rule < 0 || rule >= MICROGAME_RULES)
    return 0;
  if (action < 0 || action >= MICROGAME_RULE_ITEMS)
    return 0;
  if (!IsObjectSlotUsed(game, src))
    return 0;
  if (!IsObjectSlotUsed(game, dst))
    return 0;
  if (!IsObjectRuleSlotUsed(from, src, rule))
    return 0;
  SavedAction *dest = &((GameRules *)game)->objects[dst].rules[rule].actions[action];
  (*dest) = ((SavedObjectRules *)(from + GAME_RULES))[src].rules[rule].actions[action];
  return 1;
}
