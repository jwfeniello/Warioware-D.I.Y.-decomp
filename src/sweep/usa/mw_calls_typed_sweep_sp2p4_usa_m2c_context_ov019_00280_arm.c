/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditorFeatureUnlocked_AnyRuleSet ov019_02206430_usa_m2c_context_sweep_sp2p4_natural
#define IsEditorFeatureUnlocked_ObjectRuleBits ov019_02206530_usa_m2c_context_sweep_sp2p4_natural
#define HasAnyRuleSet target_0202e370
#define IsObjectRuleBitsNonZero target_0202e4c4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

extern M2C_UNK target_021cad24;
extern s32 HasAnyRuleSet();
extern s32 IsObjectRuleBitsNonZero();
extern s32 target_021a2c24;   /* edit session; see EDIT_SESSION_LESSON */

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(u8 **)((u8 *)&target_021cad24 + 0xB2C))
/* Game byte that locks every rule part when nonzero. */
#define GAME_LOCKED 0xE615

/* Lock tests: they return 1 when a rule part may not be edited. Edit
 * session 0 locks nothing and session 1 locks everything; a game with
 * GAME_LOCKED set is locked; in a lesson a part is locked unless the
 * lesson's rule bits mark it. */

/* Whether the rules of `object` are locked (HasAnyRuleSet). */
s32 IsEditorFeatureUnlocked_AnyRuleSet(MicrogameEditor *editor, s32 object) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (EDITED_GAME[GAME_LOCKED] != 0) {
        return 1;
    }
    if ((target_021a2c24 == EDIT_SESSION_LESSON) && (HasAnyRuleSet((s32) (EDITED_GAME + GAME_RULES), object) == 0)) {
        return 1;
    }
    return 0;
}

/* Whether condition `condition` of a rule is locked (IsObjectRuleBitsNonZero). */
s32 IsEditorFeatureUnlocked_ObjectRuleBits(MicrogameEditor *editor, s32 object, s32 rule, s32 condition) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (EDITED_GAME[GAME_LOCKED] != 0) {
        return 1;
    }
    if ((target_021a2c24 == EDIT_SESSION_LESSON) && (IsObjectRuleBitsNonZero((s32) (EDITED_GAME + GAME_RULES), object, rule, condition) == 0)) {
        return 1;
    }
    return 0;
}
