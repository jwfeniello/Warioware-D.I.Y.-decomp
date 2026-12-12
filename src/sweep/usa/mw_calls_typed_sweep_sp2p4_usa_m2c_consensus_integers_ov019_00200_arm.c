/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorListEntryButtons ov019_021fd060_usa_m2c_consensus_integers_sweep_sp2p4_boolean
#define SetAnimationActive target_0200ee2c
#define IsEditorModeAvailable target_02206698
#define CountPackedEntries target_0202de9c
#define IsEditorFeatureUnlocked target_022063dc
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

extern M2C_UNK target_021cad24;
s32 CountPackedEntries(s32);
s32 IsEditorFeatureUnlocked(MicrogameEditor *);
s32 IsEditorModeAvailable(MicrogameEditor *);
void SetAnimationActive(void *, s32);
void SetEntryAnimation(void *, s32, s32);

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(s32 *)((u8 *)&target_021cad24 + 0xB2C))

/* Toolbar controls (controls2AC8) set up for the win conditions of a group:
 * [20] moves the selected item earlier and is active for items 1 to
 * count - 1, [21] moves it later and is active up to count - 2. [6], [7],
 * [8] and [19] depend on IsEditorModeAvailable and on whether the selected
 * item is the empty slot after the last condition; CountPackedEntries
 * counts the conditions of group `rule`. */
void RefreshEditorListEntryButtons(MicrogameEditor *editor) {
    s32 groupOffset;
    s32 winConditions;
    s32 active;
    s32 canMoveEarlier;
    s32 canMoveLater;
    s32 activeSingle;

    groupOffset = editor->rule * sizeof(SavedWinConditionGroup);
    winConditions = EDITED_GAME + GAME_WIN_CONDITIONS;
    active = IsEditorModeAvailable(editor) == 0;
    SetAnimationActive(&editor->controls2AC8[6], active);
    SetAnimationActive(&editor->controls2AC8[7], IsEditorModeAvailable(editor));
    SetAnimationActive(&editor->controls2AC8[8], 0);
    active = IsEditorModeAvailable(editor) == 0;
    SetAnimationActive(&editor->controls2AC8[19], active);
    SetAnimationActive(&editor->controls2AC8[9], 0);
    SetEntryAnimation(&editor->controls2AC8[19], 0, 0);
    canMoveEarlier = (IsEditorFeatureUnlocked(editor) == 0) && (editor->item >= 1) && (editor->item <= (s32) (CountPackedEntries(winConditions + groupOffset) - 1));
    SetAnimationActive(&editor->controls2AC8[20], canMoveEarlier);
    canMoveLater = (IsEditorFeatureUnlocked(editor) == 0) && (editor->item <= (s32) (CountPackedEntries(winConditions + groupOffset) - 2));
    SetAnimationActive(&editor->controls2AC8[21], canMoveLater);
    SetAnimationActive(&editor->controls2AC8[22], 0);
    if (editor->item == CountPackedEntries(winConditions + groupOffset)) {
        SetAnimationActive(&editor->controls2AC8[6], 0);
        SetAnimationActive(&editor->controls2AC8[8], 1);
        SetAnimationActive(&editor->controls2AC8[19], 0);
    } else if (CountPackedEntries(winConditions + groupOffset) == 1) {
        activeSingle = IsEditorModeAvailable(editor) == 0;
        SetAnimationActive(&editor->controls2AC8[6], activeSingle);
        SetAnimationActive(&editor->controls2AC8[7], IsEditorModeAvailable(editor));
        SetAnimationActive(&editor->controls2AC8[19], 0);
    }
    SetEntryAnimation(&editor->ruleItemButtons[12], 0, 0);
}
