/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearWinConditionGroup main_02030708_usa_pointees
#define WriteRuleBits target_0202d610
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef signed int s32;

void WriteRuleBits(u8 *data, s32 bitOffset, s32 bitCount, s32 value);

/* A saved game up to its win conditions. */
struct GameWinConditions {
    u8 bytes[GAME_WIN_CONDITIONS];
    SavedWinConditionGroup groups[MICROGAME_WIN_GROUPS];
};

/* Empties win-condition group `group`: the kind of all six is set to 0. */
void ClearWinConditionGroup(struct GameWinConditions *game, s32 group) {
    s32 slot;

    if (group < 0) return;
    if (group >= MICROGAME_WIN_GROUPS) return;

    for (slot = 0; slot < 6; ++slot) {
        WriteRuleBits(&game->groups[group].conditions[slot].bits, RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
    }
}
