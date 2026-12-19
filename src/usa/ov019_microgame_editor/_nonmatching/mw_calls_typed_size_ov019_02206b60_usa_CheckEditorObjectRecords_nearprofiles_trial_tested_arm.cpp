/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditedGameComplete ov019_02206b60_usa_CheckEditorObjectRecords_v0
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
extern u8 gSaveManagerHigh[];
int ReadRuleBits(u8 *bits, int first, int count),
    ClampUnsigned_021e389c(int value, int minimum, int maximum);
}

/* The game being edited (SaveManagerHigh.writeRecord), and offsets from its
 * rules (SavedRules). */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define RULES_LESSON_WIN_EDIT (GAME_LESSON_WIN_EDIT - GAME_RULES)
#define RULES_WIN_CONDITIONS (GAME_WIN_CONDITIONS - GAME_RULES)
#define RULE_ACTIONS (MICROGAME_RULE_ITEMS * GAME_CONDITION_SIZE)
#define WIN_GROUP_CONDITIONS 6

/* Returns whether the player has put in everything a lesson asks for: at
 * least one win condition when the lesson has the win conditions edited
 * (GAME_LESSON_WIN_EDIT), and no condition or action left in the lesson's
 * disabled state (RULE_LOCK_DISABLED; making one sets RULE_LOCK_OPEN).
 * The lesson's exit button asks "Submit answer?" then. In an ordinary game
 * no entry is disabled, so it is always complete. */
extern "C" int IsEditedGameComplete() {
    u8 *rules = EDITED_GAME + GAME_RULES;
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
            u8 *rule = rules + object * GAME_RULES_PER_OBJECT + i * GAME_RULE_SIZE;
            for (int k = 0; k < MICROGAME_RULE_ITEMS; k++)
                if (ClampUnsigned_021e389c(ReadRuleBits(rule + k * GAME_CONDITION_SIZE,
                                                        RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH),
                                           RULE_LOCK_NONE, RULE_LOCK_OPEN) == RULE_LOCK_DISABLED)
                    return 0;
            for (int k = 0; k < MICROGAME_RULE_ITEMS; k++)
                if (ClampUnsigned_021e389c(ReadRuleBits(rule + RULE_ACTIONS + k * GAME_ACTION_SIZE,
                                                        RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH),
                                           RULE_LOCK_NONE, RULE_LOCK_OPEN) == RULE_LOCK_DISABLED)
                    return 0;
        }
    }
    return 1;
}
