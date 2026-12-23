#include "wwdiy/microgame_engine.h"
#include "wwdiy/save_access.h"

extern "C" {
int ReadRuleBits(u8 *bits, int first, int count),
    ClampRuleValue(int value, int minimum, int maximum);
}

/* Offsets from the edited game's rules (SavedRules). */
#define RULES_LESSON_WIN_EDIT (GAME_LESSON_WIN_EDIT - GAME_RULES)
#define RULES_WIN_CONDITIONS (GAME_WIN_CONDITIONS - GAME_RULES)
#define RULE_ACTIONS (MICROGAME_RULE_ITEMS * GAME_CONDITION_SIZE)
#define WIN_GROUP_CONDITIONS 6

static inline u8 *RuleOf(u8 *rules, int object, int rule) {
    return rules + object * GAME_RULES_PER_OBJECT + rule * GAME_RULE_SIZE;
}

/* Returns whether the player has put in everything a lesson asks for: at
 * least one win condition when the lesson has the win conditions edited
 * (GAME_LESSON_WIN_EDIT), and no condition or action left in the lesson's
 * disabled state (RULE_LOCK_DISABLED; making one sets RULE_LOCK_OPEN).
 * The lesson's exit button asks "Submit answer?" then. In an ordinary game
 * no entry is disabled, so it is always complete. */
extern "C" int IsEditedGameComplete() {
    u8 *rules = gSaveManager.EditedRules();
    if (rules[RULES_LESSON_WIN_EDIT] == 1) {
        int any = 0;
        for (int group = 0; group < MICROGAME_WIN_GROUPS; group++)
            for (int i = 0; i < WIN_GROUP_CONDITIONS; i++)
                if (ReadRuleBits(rules + RULES_WIN_CONDITIONS + group * WIN_GROUP_CONDITIONS + i,
                                 RULE_KIND_BIT, RULE_KIND_WIDTH))
                    any = 1;
        if (!any)
            return 0;
    }
    for (int object = 0; object < MICROGAME_OBJECTS; object++) {
        for (int i = 0; i < MICROGAME_RULES; i++) {
            for (int k = 0; k < MICROGAME_RULE_ITEMS; k++)
                if (ClampRuleValue(ReadRuleBits(RuleOf(rules, object, i) + k * GAME_CONDITION_SIZE,
                                                        RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH),
                                           RULE_LOCK_NONE, RULE_LOCK_OPEN) == RULE_LOCK_DISABLED)
                    return 0;
            for (int k = 0; k < MICROGAME_RULE_ITEMS; k++)
                if (ClampRuleValue(ReadRuleBits(RuleOf(rules, object, i) + RULE_ACTIONS + k * GAME_ACTION_SIZE,
                                                        RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH),
                                           RULE_LOCK_NONE, RULE_LOCK_OPEN) == RULE_LOCK_DISABLED)
                    return 0;
        }
    }
    return 1;
}
