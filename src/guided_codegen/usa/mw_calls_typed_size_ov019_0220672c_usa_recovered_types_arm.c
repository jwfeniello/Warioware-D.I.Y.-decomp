/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareLessonTemplateRules ov019_0220672c_usa_recovered_types
#define WriteRuleBits target_0202d610
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/microgame.h"

#define AppState gSaveManagerHigh
extern int AppState;
void WriteRuleBits(u8 *record, int bit, int width, unsigned value);

#define LESSON_NUMBER (*(int *)((u8 *)&AppState + 0xb54))  // 0-based
#define EDITED_GAME (*(u8 **)((u8 *)&AppState + 0xb2c))

// Byte addresses within the packed rules (see SavedRules).
#define CONDITION(object, rule, slot)     (rules + (object) * GAME_RULES_PER_OBJECT + (rule) * GAME_RULE_SIZE + (slot) * GAME_CONDITION_SIZE)
#define ACTION(object, rule, slot)     (rules + (object) * GAME_RULES_PER_OBJECT + (rule) * GAME_RULE_SIZE +      6 * GAME_CONDITION_SIZE + (slot) * GAME_ACTION_SIZE)
#define DisableCondition(object, rule, slot) WriteRuleBits(CONDITION(object, rule, slot), 52, 2, 1)
#define DisableAction(object, rule, slot) WriteRuleBits(ACTION(object, rule, slot), 68, 2, 1)
#define ClearAction(object, rule, slot) WriteRuleBits(ACTION(object, rule, slot), 0, 4, 0)  // kind = none

// Prepares the template microgame for a rule editor lesson: disables the
// condition or action the lesson asks the player to make (the 2-bit field at
// bits 52-53 of a condition or 68-69 of an action set to 1 disables it).
// The win-condition lessons (8, 16, 24, 32) clear every win condition and
// allow win-condition edits; lessons 21 and 29 also clear two actions.
void PrepareLessonTemplateRules(void) {
    u8 *rules;
    int group;
    int slot;
    unsigned lesson;

    lesson = LESSON_NUMBER + 1;
    rules = EDITED_GAME + GAME_RULES;
    switch (lesson) {
    case 1:
        DisableCondition(0, 2, 0);
        return;
    case 2:
        DisableCondition(0, 2, 0);
        return;
    case 3:
        DisableCondition(0, 1, 0);
        return;
    case 4:
        DisableCondition(0, 1, 0);
        return;
    case 5:
        DisableCondition(1, 2, 0);
        return;
    case 6:
        DisableAction(0, 2, 2);
        return;
    case 7:
        DisableAction(0, 1, 0);
        return;
    case 8:
    case 16:
    case 24:
    case 32:
        // Clear every win condition.
        group = 0;
        rules[GAME_LESSON_WIN_EDIT - GAME_RULES] = 1;
        do {
            slot = 0;
        clear_slot:
            WriteRuleBits(rules + GAME_WIN_CONDITIONS - GAME_RULES + group * 6 + slot, 0, 4, 0);
            slot += 1;
            if (slot < 6) {
                goto clear_slot;
            }
            group += 1;
        } while (group < 6);
        return;
    case 9:
        DisableCondition(0, 2, 0);
        return;
    case 10:
        DisableCondition(0, 2, 0);
        return;
    case 11:
        DisableCondition(1, 1, 0);
        return;
    case 12:
        DisableCondition(1, 1, 1);
        return;
    case 13:
        DisableCondition(0, 2, 1);
        return;
    case 14:
        DisableAction(0, 1, 0);
        return;
    case 15:
        DisableAction(1, 1, 0);
        return;
    case 17:
        DisableCondition(0, 4, 1);
        return;
    case 18:
        DisableCondition(0, 2, 0);
        return;
    case 19:
        DisableCondition(0, 1, 1);
        return;
    case 20:
        DisableAction(0, 1, 0);
        return;
    case 21:
        DisableAction(0, 0, 0);
        DisableAction(0, 0, 1);
        ClearAction(0, 0, 0);
        ClearAction(0, 0, 1);
        return;
    case 22:
        DisableAction(0, 1, 0);
        return;
    case 23:
        DisableAction(0, 1, 0);
        return;
    case 25:
        DisableCondition(0, 5, 0);
        return;
    case 26:
        DisableCondition(0, 5, 1);
        return;
    case 27:
        DisableCondition(0, 1, 1);
        return;
    case 28:
        DisableCondition(2, 3, 1);
        return;
    case 29:
        DisableAction(1, 0, 0);
        DisableAction(1, 0, 1);
        ClearAction(1, 0, 0);
        ClearAction(1, 0, 1);
        rules[GAME_OBJECT_ORDER - GAME_RULES] = 0;  // the first object of the order
        return;
    case 30:
        DisableAction(1, 2, 0);
        return;
    case 31:
        DisableAction(0, 1, 0);
        return;
    default:
        return;
    }
}
