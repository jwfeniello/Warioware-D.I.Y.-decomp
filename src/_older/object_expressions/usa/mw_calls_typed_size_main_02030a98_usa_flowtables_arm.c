/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasAnyMicrogameObject main_02030a98_usa_flowtables
#define CountRuleActions target_0202de40
/* NAMES END */
#include "wwdiy/microgame.h"

typedef int s32;

s32 CountRuleActions(s32);  /* actions of a packed rule */

/* Returns 1 when any of the 15 objects has a start rule (an action in its
 * rule 0), that is when the game has an object. The address is computed in
 * ints, as generated. */
s32 HasAnyMicrogameObject(s32 game) {
    s32 object;

    object = 0;
    while (object < 15) {
        if (CountRuleActions((object * GAME_RULES_PER_OBJECT) + (game + GAME_RULES)) != 0) {
            return 1;
        }
        object += 1;
    }
    return 0;
}
