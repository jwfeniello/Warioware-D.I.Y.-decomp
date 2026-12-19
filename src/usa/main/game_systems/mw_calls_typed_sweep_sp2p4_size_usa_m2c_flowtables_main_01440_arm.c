/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreGamesEqual main_020308d8_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define HasAnyMicrogameObject main_02030a98_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define CountRuleActions target_0202de40
/* NAMES END */
#include "wwdiy/microgame_engine.h"

int CountRuleActions();

/* Older version, not used by the build (the current one is in
 * mw_calls_typed_size_main_020308d8_usa_flowtables_arm.c): whether two games
 * are the same, byte by byte. */
int AreGamesEqual(u8 *game, u8 *other) {
    int i;
    u8 *a;
    u8 *b;
    u8 fromA;
    u8 fromB;

    a = game;
    b = other;
    if (b == 0) {
        return 0;
    }
    i = 0;
    while (i < GAME_SIZE) {
        fromB = *b;
        b += 1;
        fromA = *a;
        a += 1;
        if (fromB != fromA) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

/* Whether the game has any object. Every object has the two actions of rule 0
 * (start art and position), so it counts those. */
int HasAnyMicrogameObject(u8 *game) {
    int object;

    object = 0;
    while (object < MICROGAME_OBJECTS) {
        if (CountRuleActions(&((SavedRules *)(game + GAME_RULES))->objects[object]) != 0) {
            return 1;
        }
        object += 1;
    }
    return 0;
}
