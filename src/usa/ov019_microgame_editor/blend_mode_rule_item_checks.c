typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */
#include "wwdiy/decls/main_data.h"

s32 IsRuleConditionLocked();
s32 IsRuleActionLocked();
extern u8 gSaveManagerHigh[];
s32 CountRuleConditions();
s32 CountRuleActions();
s32 IsLessonConditionOpened();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (the same
 * address as CurrentGame, data_021cb850). The retail code addresses it from
 * data_021cad24, so the relocation must name that symbol. */
#define EDITED_GAME (*(u8 **)((u8 *)gSaveManagerHigh + 0xB2C))
/* The saved rules of the selected object and rule. */
#define SELECTED_SAVED_RULE(editor) \
    (&((SavedRules *)(EDITED_GAME + GAME_RULES))->objects[(editor)->object].rules[(editor)->rule])

/* As SetEditorTallMaps, but with both layers scrolled 12 pixels to the side:
 * maps of 256 x 512 pixels (size 2) for BG0 and BG3 of the main screen. */
void SetEditorTallMapsShifted(void) {
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0xC;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[3][0] = 0xC;
    gScreens[SCREEN_MAIN].bgScroll[3][1] = 0;
    gScreens[SCREEN_MAIN].bg0ScreenSize = 2;
    gScreens[SCREEN_MAIN].bg3TextSize = 2;
}

/* The same with maps of 512 x 256 pixels (size 1), as SetEditorWideMaps. */
void SetEditorWideMapsShifted(void) {
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0xC;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[3][0] = 0xC;
    gScreens[SCREEN_MAIN].bgScroll[3][1] = 0;
    gScreens[SCREEN_MAIN].bg0ScreenSize = 1;
    gScreens[SCREEN_MAIN].bg3TextSize = 1;
}

/* Returns 1 when rule item `item` is the first empty action slot of the
 * selected rule (CountRuleActions counts its actions). */
s32 IsFirstEmptyActionItem(MicrogameEditor *editor, s32 item) {
    s32 actions;

    actions = CountRuleActions(SELECTED_SAVED_RULE(editor));
    if ((actions <= 6) && (item == (actions + EDITOR_FIRST_ACTION_ITEM))) {
        return 1;
    }
    return 0;
}

/* Returns 1 when rule item `item` is the first empty condition slot of the
 * selected rule (CountRuleConditions counts its conditions). */
s32 IsFirstEmptyConditionItem(MicrogameEditor *editor, s32 item) {
    s32 conditions;

    conditions = CountRuleConditions(SELECTED_SAVED_RULE(editor));
    if ((conditions < 6) && (item == conditions)) {
        return 1;
    }
    return 0;
}

/* Returns 1 in a lesson when IsLessonConditionOpened holds for the rules of the
 * edited game. */
s32 IsEditorRuleValueTwo(void) {
    if ((gEditLock == EDIT_SESSION_LESSON) && (IsLessonConditionOpened(EDITED_GAME + GAME_RULES) != 0)) {
        return 1;
    }
    return 0;
}

/* Lesson check for one rule item: items 0-5 (conditions) go to
 * IsRuleConditionLocked with the arguments unchanged,
 * actions to IsRuleActionLocked with the action number. */
void IsRuleItemLocked(MicrogameEditor *editor, s32 object, s32 rule, s32 item) {
    if (item < EDITOR_FIRST_ACTION_ITEM) {
        IsRuleConditionLocked();
        return;
    }
    IsRuleActionLocked(editor, object, rule, item - EDITOR_FIRST_ACTION_ITEM);
}
