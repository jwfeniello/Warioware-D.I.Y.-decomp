/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginEditorPanelReturnTransition ov019_02204da0_usa_m2c_consensus_sweep_sp2p4_byte
#define IsObjectFollowChainClear ov019_02206288_usa_m2c_consensus_sweep_sp2p4_natural
#define IsEditorFeatureUnlocked_RuleBitsSet ov019_022064a0_usa_m2c_consensus_sweep_sp2p4_natural
#define IsEditorFeatureUnlocked_RuleValue ov019_022065a0_usa_m2c_consensus_sweep_sp2p4_natural
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define CountActiveRuleEntries target_0202de40
#define CheckRuleBitsSet target_0202e3b4
#define IsRuleValueNonZero target_0202e504
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define InvalidateEditorListItems target_021fc764
#define StartEditorHeaderMotionShort target_02204e44
#define StartEditorHeaderMotionLong target_02204f40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;   /* edit session; see EDIT_SESSION_LESSON */
s32 CountActiveRuleEntries(s32);
s32 CheckRuleBitsSet(s32, s32, s32);
s32 IsRuleValueNonZero(s32, s32, s32, s32);
s32 target_02206288(MicrogameEditor *, s32, s32);   /* IsObjectFollowChainClear itself */
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void InvalidateEditorListItems(MicrogameEditor *);
void StartEditorHeaderMotionShort(MicrogameEditor *);
void StartEditorHeaderMotionLong(MicrogameEditor *);

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME_WORD (*(s32 *)((u8 *)&target_021cad24 + 0xB2C))
#define EDITED_GAME (*(u8 **)((u8 *)&target_021cad24 + 0xB2C))
/* Game byte checked by the lock tests below; when it is nonzero every rule
 * part is locked. */
#define GAME_LOCKED 0xE615

/* Starts the transition back from a panel: marks the scene busy, stops sound
 * 0x29E0, re-enables the list, runs the short header motion in states 0-2
 * and the long one otherwise, enables panel 0xECD8 and toolbar control 3,
 * and plays sound effect 0xE0. */
void BeginEditorPanelReturnTransition(MicrogameEditor *editor) {
    s32 state;
    s32 longMotion;

    state = editor->state.current;
    longMotion = 1;
    if (state == EDITOR_TOP) {
        longMotion = 0;
    }
    if (state == EDITOR_OBJECT_RULE) {
        longMotion = 0;
    }
    if (state == 2) {
        longMotion = 0;
    }
    editor->control.flags = (u8) (editor->control.flags | CONTROL_BUSY);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    InvalidateEditorListItems(editor);
    if (longMotion != 0) {
        StartEditorHeaderMotionLong(editor);
    } else {
        StartEditorHeaderMotionShort(editor);
    }
    editor->panelECD8.inputFlags = (u8) ((editor->panelECD8.inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    editor->controls2AC8[3].inputFlags = (u8) ((editor->controls2AC8[3].inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED);
    PlaySoundEffect(editor->soundEffects, 0xE0);
}

/* Returns 0 when making `follower` follow `object` would close a loop:
 * follows the chain of objects through action 1 of rule 0 (bits 4-6 = 1,
 * probably "attached"; bits 13-16 the object followed) and fails when it reaches
 * `follower`. An object whose rule 0 has no actions returns 0; one that is
 * not attached returns 1. Recurses through its own address. */
s32 IsObjectFollowChainClear(MicrogameEditor *editor, s32 follower, s32 object) {
    SavedRule *startRule;   /* rule 0 of `object` */
    u32 followed;

    startRule = &((SavedRules *)(EDITED_GAME_WORD + GAME_RULES))->objects[object].rules[0];
    if (CountActiveRuleEntries((s32) startRule) == 0) {
        return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits((s32) &startRule->actions[1], 4, 3), 0U, 1U) != 1) {
        return 1;
    }
    followed = ClampUnsigned_021e389c(ReadRuleBits((s32) &startRule->actions[1], 13, 4), 0U, 14U);
    if (followed == follower) {
        return 0;
    }
    return target_02206288(editor, follower, (s32) followed);
}

/* Lock tests: they return 1 when a rule part may not be edited. Edit
 * session 0 locks nothing and session 1 locks everything; a game with
 * GAME_LOCKED set is locked; in a lesson a part is locked unless the
 * lesson's rule bits mark it. */

/* Whether rule `rule` of `object` is locked (CheckRuleBitsSet). */
s32 IsEditorFeatureUnlocked_RuleBitsSet(MicrogameEditor *editor, s32 object, s32 rule) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (EDITED_GAME[GAME_LOCKED] != 0) {
        return 1;
    }
    if ((target_021a2c24 == EDIT_SESSION_LESSON) && (CheckRuleBitsSet((s32) (EDITED_GAME + GAME_RULES), object, rule) == 0)) {
        return 1;
    }
    return 0;
}

/* Whether action `action` of a rule is locked (IsRuleValueNonZero). */
s32 IsEditorFeatureUnlocked_RuleValue(MicrogameEditor *editor, s32 object, s32 rule, s32 action) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (EDITED_GAME[GAME_LOCKED] != 0) {
        return 1;
    }
    if ((target_021a2c24 == EDIT_SESSION_LESSON) && (IsRuleValueNonZero((s32) (EDITED_GAME + GAME_RULES), object, rule, action) == 0)) {
        return 1;
    }
    return 0;
}
