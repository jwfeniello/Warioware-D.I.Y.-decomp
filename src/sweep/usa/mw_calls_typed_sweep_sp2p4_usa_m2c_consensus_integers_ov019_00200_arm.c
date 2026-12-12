/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorListEntryButtons ov019_021fd060_usa_m2c_consensus_integers_sweep_sp2p4_boolean
#define SetAnimationActive target_0200ee2c
#define IsWinConditionsLocked target_02206698
#define CountWinConditions target_0202de9c
#define IsNewRuleLocked target_022063dc
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

extern M2C_UNK gSaveManagerHigh;
s32 CountWinConditions(s32);
s32 IsNewRuleLocked(MicrogameEditor *);
s32 IsWinConditionsLocked(MicrogameEditor *);
void SetAnimationActive(void *, s32);
void SetEntryAnimation(void *, s32, s32);

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))

/* Toolbar controls (controls2AC8) set up for the win conditions of a group:
 * [20] moves the selected item earlier and is active for items 1 to
 * count - 1, [21] moves it later and is active up to count - 2. [6], [7],
 * [8] and [19] depend on IsWinConditionsLocked and on whether the selected
 * item is the empty slot after the last condition; CountWinConditions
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
    active = IsWinConditionsLocked(editor) == 0;
    SetAnimationActive(&editor->controls2AC8[6], active);
    SetAnimationActive(&editor->controls2AC8[7], IsWinConditionsLocked(editor));
    SetAnimationActive(&editor->controls2AC8[8], 0);
    active = IsWinConditionsLocked(editor) == 0;
    SetAnimationActive(&editor->controls2AC8[19], active);
    SetAnimationActive(&editor->controls2AC8[9], 0);
    SetEntryAnimation(&editor->controls2AC8[19], 0, 0);
    canMoveEarlier = (IsNewRuleLocked(editor) == 0) && (editor->item >= 1) && (editor->item <= (s32) (CountWinConditions(winConditions + groupOffset) - 1));
    SetAnimationActive(&editor->controls2AC8[20], canMoveEarlier);
    canMoveLater = (IsNewRuleLocked(editor) == 0) && (editor->item <= (s32) (CountWinConditions(winConditions + groupOffset) - 2));
    SetAnimationActive(&editor->controls2AC8[21], canMoveLater);
    SetAnimationActive(&editor->controls2AC8[22], 0);
    if (editor->item == CountWinConditions(winConditions + groupOffset)) {
        SetAnimationActive(&editor->controls2AC8[6], 0);
        SetAnimationActive(&editor->controls2AC8[8], 1);
        SetAnimationActive(&editor->controls2AC8[19], 0);
    } else if (CountWinConditions(winConditions + groupOffset) == 1) {
        activeSingle = IsWinConditionsLocked(editor) == 0;
        SetAnimationActive(&editor->controls2AC8[6], activeSingle);
        SetAnimationActive(&editor->controls2AC8[7], IsWinConditionsLocked(editor));
        SetAnimationActive(&editor->controls2AC8[19], 0);
    }
    SetEntryAnimation(&editor->ruleItemButtons[12], 0, 0);
}
