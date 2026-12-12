/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorBlendMode2 ov019_02204444_usa_m2c
#define SetEditorBlendMode1 ov019_022043e8_usa_m2c
#define IsNextRuleSlotIndex ov019_02206380_usa_m2c
#define IsCurrentEditorCellType ov019_02206328_usa_m2c
#define IsEditorRuleValueTwo ov019_02206610_usa_m2c
#define SetEditorControlByIndex ov019_02206510_usa_m2c
#define IsEditorFeatureUnlocked_ObjectRuleBits target_02206530
#define IsEditorFeatureUnlocked_RuleValue target_022065a0
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define IsObjectRuleBitsTwo target_0202e54c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_editor.h"

 IsEditorFeatureUnlocked_ObjectRuleBits();
 IsEditorFeatureUnlocked_RuleValue();
/* data_020c94f4: background layer settings. */
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;   /* EDIT_SESSION_LESSON while a lesson runs */
s32 CountActiveRuleEntries_0202dde8();
s32 CountActiveRuleEntries();
s32 IsObjectRuleBitsTwo();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (the same
 * address as CurrentGame, data_021cb850). The retail code addresses it from
 * data_021cad24, so the relocation must name that symbol. */
#define EDITED_GAME (*(u8 **)((u8 *)&target_021cad24 + 0xB2C))
/* The saved rules of the selected object and rule. */
#define SELECTED_SAVED_RULE(editor) \
    (&((SavedRules *)(EDITED_GAME + GAME_RULES))->objects[(editor)->object].rules[(editor)->rule])

/* Scrolls both main-screen layers to (12, 0) and sets words 0x14 and 0x4C
 * of the layer settings to 2. */
void SetEditorBlendMode2(void) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 2;
}

/* As SetEditorBlendMode2, setting words 0x14 and 0x4C to 1. */
void SetEditorBlendMode1(void) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 1;
}

/* Returns 1 when rule item `item` is the first empty action slot of the
 * selected rule (CountActiveRuleEntries counts its actions). */
s32 IsNextRuleSlotIndex(MicrogameEditor *editor, s32 item) {
    s32 actions;

    actions = CountActiveRuleEntries(SELECTED_SAVED_RULE(editor));
    if ((actions <= 6) && (item == (actions + EDITOR_FIRST_ACTION_ITEM))) {
        return 1;
    }
    return 0;
}

/* Returns 1 when rule item `item` is the first empty condition slot of the
 * selected rule (CountActiveRuleEntries_0202dde8 counts its conditions). */
s32 IsCurrentEditorCellType(MicrogameEditor *editor, s32 item) {
    s32 conditions;

    conditions = CountActiveRuleEntries_0202dde8(SELECTED_SAVED_RULE(editor));
    if ((conditions < 6) && (item == conditions)) {
        return 1;
    }
    return 0;
}

/* Returns 1 in a lesson when IsObjectRuleBitsTwo holds for the rules of the
 * edited game. */
s32 IsEditorRuleValueTwo(void) {
    if ((target_021a2c24 == EDIT_SESSION_LESSON) && (IsObjectRuleBitsTwo(EDITED_GAME + GAME_RULES) != 0)) {
        return 1;
    }
    return 0;
}

/* Lesson check for one rule item: items 0-5 (conditions) go to
 * IsEditorFeatureUnlocked_ObjectRuleBits with the arguments unchanged,
 * actions to IsEditorFeatureUnlocked_RuleValue with the action number. */
void SetEditorControlByIndex(MicrogameEditor *editor, s32 object, s32 rule, s32 item) {
    if (item < EDITOR_FIRST_ACTION_ITEM) {
        IsEditorFeatureUnlocked_ObjectRuleBits();
        return;
    }
    IsEditorFeatureUnlocked_RuleValue(editor, object, rule, item - EDITOR_FIRST_ACTION_ITEM);
}
