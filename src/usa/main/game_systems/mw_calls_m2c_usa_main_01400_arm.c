/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsLessonConditionOpened main_0202e54c_usa_m2c
#define SetSavedArtRate main_0202e5d4_usa_m2c
#define ClearGameRules main_0202e7e4_usa_m2c
#define IsLessonActionOpened main_0202e58c_usa_m2c
#define IsLessonAction main_0202e504_usa_m2c
#define IsLessonCondition main_0202e4c4_usa_m2c
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define MemFill32 target_02095568
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void MemFill32();
unsigned int ReadRuleBits();
unsigned int ClampUnsigned_0202dcec();

/* The rules of a game as stored: rules[object].rules[rule]. The lesson state
 * of a condition or action is described at RULE_CONDITION_LOCK_BIT in
 * wwdiy/microgame.h. */
#define CONDITION_STATE(objects, object, rule, item) \
    ClampUnsigned_0202dcec(ReadRuleBits(&(objects)[object].rules[rule].conditions[item], \
                                        RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH), 0, RULE_LOCK_OPEN)
#define ACTION_STATE(objects, object, rule, item) \
    ClampUnsigned_0202dcec(ReadRuleBits(&(objects)[object].rules[rule].actions[item], \
                                        RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH), 0, RULE_LOCK_OPEN)
#define GAME_RULES_BLOCK_SIZE 0x2EE0       /* the rules up to the editing statistics */

/* Whether a condition is one of a lesson that the player has made. */
int IsLessonConditionOpened(SavedObjectRules *objects, int object, int rule, int item) {
    if (CONDITION_STATE(objects, object, rule, item) == RULE_LOCK_OPEN) {
        return 1;
    }
    return 0;
}

/* Sets the speed (SavedArt.rate) of art `art` of a saved object. */
void SetSavedArtRate(SavedObject *object, int art, u8 rate) {
    if (art < 0) {
        return;
    }
    if (art < MICROGAME_ARTS) {
        object->arts[art].rate = rate;
    }
}

/* Clears the rules of a game and all that follows them up to the editing
 * statistics: the win conditions, the command text, the object order and the
 * lesson settings. */
void ClearGameRules(u8 *game) {
    MemFill32(0, game + GAME_RULES, GAME_RULES_BLOCK_SIZE);
}

/* Whether an action is one of a lesson that the player has made. */
int IsLessonActionOpened(SavedObjectRules *objects, int object, int rule, int item) {
    if (ACTION_STATE(objects, object, rule, item) == RULE_LOCK_OPEN) {
        return 1;
    }
    return 0;
}

/* Whether an action belongs to a lesson, made or not. */
int IsLessonAction(SavedObjectRules *objects, int object, int rule, int item) {
    if (ACTION_STATE(objects, object, rule, item) != RULE_LOCK_NONE) {
        return 1;
    }
    return 0;
}

/* Whether a condition belongs to a lesson, made or not. */
int IsLessonCondition(SavedObjectRules *objects, int object, int rule, int item) {
    if (CONDITION_STATE(objects, object, rule, item) != RULE_LOCK_NONE) {
        return 1;
    }
    return 0;
}
