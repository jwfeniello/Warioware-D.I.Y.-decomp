/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameRuleEntries main_02030054_usa_m2c_composed
#define IsObjectSlotUsed target_02030964
#define CopyRuleEntries target_0202f5a8
#define IsObjectRuleSlotUsed target_02030a34
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void CopyRuleEntries();                    /* (to, from) */
int IsObjectSlotUsed();
int IsObjectRuleSlotUsed();

#define SAVED_RULES(game) ((SavedRules *)((game) + GAME_RULES))

/* Copies rule `rule` of object `sourceObject` in `source` to the same rule of
 * object `destObject` in `game`. Both objects must exist in `game`, and the
 * rule must have an action. Returns 0 when nothing was copied. */
int CopyMicrogameRuleEntries(u8 *game, u8 *source, int sourceObject, int destObject, int rule) {
    if (source == 0) {
        return 0;
    }
    if ((sourceObject < 0) || (sourceObject >= MICROGAME_OBJECTS)) {
        return 0;
    }
    if ((destObject < 0) || (destObject >= MICROGAME_OBJECTS)) {
        return 0;
    }
    if ((rule < 0) || (rule >= MICROGAME_RULES)) {
        return 0;
    }
    if (IsObjectSlotUsed(game, sourceObject) == 0) {
        return 0;
    }
    if (IsObjectSlotUsed(game, destObject) == 0) {
        return 0;
    }
    if (IsObjectRuleSlotUsed(source, sourceObject, rule) == 0) {
        return 0;
    }
    CopyRuleEntries(&SAVED_RULES(game)->objects[destObject].rules[rule],
                    &SAVED_RULES(source)->objects[sourceObject].rules[rule]);
    return 1;
}
