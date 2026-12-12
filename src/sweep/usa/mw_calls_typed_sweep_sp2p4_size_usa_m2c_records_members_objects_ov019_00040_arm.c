/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorSubpanelCloseButton ov019_021e7da8_usa_m2c_records_members_objects_sweep_sp2p4_args_s
#define ActivateButtonAndPlaySound target_02037bd4
#define gNoCallback target_020bfc00
#define StopSoundHandle_02005be0 target_02005be0
#define ResetEditorIdleTimer target_02039d3c
#define InvalidateEditorListItems target_021fc764
#define AnimateEditorSlotControlMove target_021fd270
#define SetupScrolledPanelSlideB target_0220323c
#define PositionEditorPanel_0220421c target_0220421c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;   /* the empty callback */
void StopSoundHandle_02005be0();
void ActivateButtonAndPlaySound();
void ResetEditorIdleTimer();
void InvalidateEditorListItems();
void AnimateEditorSlotControlMove();
void SetupScrolledPanelSlideB();
void PositionEditorPanel_0220421c();

/* Close button of the condition, action and win-condition set-up panels:
 * plays the button (animation 1, 4 or 7), starts the panel transition
 * (CONTROL_BUSY), slides panel 0x215A0 away, re-enables the list, stops
 * sound 0x29E0, disables the action highlight controls and controls 15, 16
 * and 18 of the group at 0x2AC8, then moves on to the next condition, action
 * or win condition and restarts the idle timer. */
void HandleEditorSubpanelCloseButton(MicrogameEditor *editor, EditorControl *button) {
    s32 stackArg;   /* fifth argument of ActivateButtonAndPlaySound */

    switch ((u32) editor->state.current) {
    case EDITOR_EDIT_CONDITION:
        stackArg = 0;
        ActivateButtonAndPlaySound(editor, button, 0U, 1, stackArg);
        break;
    case EDITOR_EDIT_ACTION:
        stackArg = 0;
        ActivateButtonAndPlaySound(editor, button, 0U, 4, stackArg);
        break;
    case EDITOR_EDIT_WIN_CONDITION:
        stackArg = 0;
        ActivateButtonAndPlaySound(editor, button, 0U, 7, stackArg);
        break;
    }
    editor->control.flags |= CONTROL_BUSY;
    SetupScrolledPanelSlideB(editor, &editor->confirmPanel);
    InvalidateEditorListItems(editor);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    PositionEditorPanel_0220421c(editor, gNoCallback);
    editor->controlsEDB0[1].inputFlags &= ~CONTROL_ENABLED;
    /* CONTROL_ENABLED of control 0, read as a bit field. */
    if (((u32) (editor->controlsEDB0[0].inputFlags << 31) >> 31) != 0) {
        AnimateEditorSlotControlMove(editor, 0, 2);
        editor->controlsEDB0[0].inputFlags &= ~CONTROL_ENABLED;
    }
    editor->controls2AC8[15].inputFlags &= ~CONTROL_ENABLED;
    editor->controls2AC8[16].inputFlags &= ~CONTROL_ENABLED;
    editor->controls2AC8[18].inputFlags &= ~CONTROL_ENABLED;
    switch ((u32) editor->state.current) {
    case EDITOR_EDIT_WIN_CONDITION:
        editor->conditionIndex += 1;
        break;
    case EDITOR_EDIT_CONDITION:
        editor->conditionIndex += 1;
        break;
    case EDITOR_EDIT_ACTION:
        editor->actionIndex += 1;
        break;
    }
    ResetEditorIdleTimer(editor);
}
