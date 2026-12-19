/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountGameActions main_02031d24_usa_m2c
#define CountFramesOfObjectSize main_02031c24_usa_m2c
#define CountGameConditions main_02031ca4_usa_m2c
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CountRuleConditions target_0202dde8
#define CountRuleActions target_0202de40
#define GetSavedArtFrameCount target_0202e664
#define GetObjectSize target_02030fec
/* NAMES END */
#include "wwdiy/microgame_engine.h"

int CountRuleConditions();
int CountRuleActions();
int GetSavedArtFrameCount();
int IsObjectSlotUsed();
int IsObjectRuleSlotUsed();
int GetObjectSize();

#define SAVED_RULES(game) ((SavedRules *)((game) + GAME_RULES))

/* Counts the actions of all rules of the game; rule 0, the start state, does
 * not count. */
int CountGameActions(u8 *game) {
    int count;
    int total;
    int object;
    int rule;

    total = 0;
    object = 0;
    do {
        if ((IsObjectSlotUsed(game, object) != 0) && (IsObjectRuleSlotUsed(game, object, 0) != 0)) {
            rule = 1;
            do {
                count = CountRuleActions(&SAVED_RULES(game)->objects[object].rules[rule]);
                rule += 1;
                total += count;
            } while (rule < MICROGAME_RULES);
        }
        object += 1;
    } while (object < MICROGAME_OBJECTS);
    return total;
}

/* Counts the animation frames of all objects of one art size (0-3). */
int CountFramesOfObjectSize(u8 *game, int size) {
    int count;
    int total;
    int object;
    int art;

    total = 0;
    object = 0;
    do {
        if ((IsObjectSlotUsed(game, object) != 0) && (size == GetObjectSize(game, object))) {
            art = 0;
            do {
                count = GetSavedArtFrameCount(&((SavedObject *)(game + GAME_OBJECT_RECORDS))[object], art);
                art += 1;
                total += count;
            } while (art < MICROGAME_ARTS);
        }
        object += 1;
    } while (object < MICROGAME_OBJECTS);
    return total;
}

/* Counts the conditions of all rules of the game except rule 0. */
int CountGameConditions(u8 *game) {
    int count;
    int total;
    int object;
    int rule;

    total = 0;
    object = 0;
    do {
        if ((IsObjectSlotUsed(game, object) != 0) && (IsObjectRuleSlotUsed(game, object, 0) != 0)) {
            rule = 1;
            do {
                count = CountRuleConditions(&SAVED_RULES(game)->objects[object].rules[rule]);
                rule += 1;
                total += count;
            } while (rule < MICROGAME_RULES);
        }
        object += 1;
    } while (object < MICROGAME_OBJECTS);
    return total;
}
