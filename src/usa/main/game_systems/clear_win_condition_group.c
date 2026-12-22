#include "wwdiy/microgame_engine.h"
#include "wwdiy/decls/main_game_systems.h"

typedef signed int s32;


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
