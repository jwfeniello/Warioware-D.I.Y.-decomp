#include "wwdiy/microgame_engine.h"

void MIi_CpuClearFast();
unsigned int ReadRuleBits();
unsigned int ClampRuleField();

/* The rules of a game as stored: rules[object].rules[rule]. The lesson state
 * of a condition or action is described at RULE_CONDITION_LOCK_BIT in
 * wwdiy/microgame.h. */
#define CONDITION_STATE(objects, object, rule, item) \
    ClampRuleField(ReadRuleBits(&(objects)[object].rules[rule].conditions[item], \
                                        RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH), 0, RULE_LOCK_OPEN)
#define ACTION_STATE(objects, object, rule, item) \
    ClampRuleField(ReadRuleBits(&(objects)[object].rules[rule].actions[item], \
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
    MIi_CpuClearFast(0, game + GAME_RULES, GAME_RULES_BLOCK_SIZE);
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
