/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginEditorPanelCloseTransition ov019_02204474_usa_recovered_operand
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define GetEditorToolbarOffset target_02203634
#define HideEditorPanelWithMotion target_02039864
#define AnimateEditorPanel target_0220484c
#define RedrawSetupTextAndLowerPreview target_02204984
#define AnimateEditorControl target_02204bf0
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEditorInputMode2 target_02204418
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;  /* the empty callback */
s16 GetEditorToolbarOffset(MicrogameEditor *);
void PlaySoundEffect(unsigned char *player, s32 sound);
void StopSoundHandle_02005be0(unsigned char *handle, s32);
void SetControlVisibility(void *control, s32 visible);
void SetAnimationActive(void *control, s32 active);
void SetAnimationCallback(EditorPanel *, s32 slot, EditorCallback callback);
void MoveWidgetToAbsolutePositionAlt(EditorPanel *, s16 x, s32 y, u16, u8);
void HideEditorPanelWithMotion(MicrogameEditor *);
void target_021fbc8c(MicrogameEditor *, s32, s32 closingSetup);
void SetEditorInputMode2(MicrogameEditor *);
void AnimateEditorPanel(MicrogameEditor *);
void RedrawSetupTextAndLowerPreview(MicrogameEditor *);
void AnimateEditorControl(MicrogameEditor *);

#define SOUND_PANEL_CLOSE 0xDF

/* Starts closing the open panel: marks the scene control busy, then, in
 * the object choice states (10, 21, 23, 35, 46, 48, 53, 66), slides
 * objectInfoPanel to (256, GetEditorToolbarOffset) and clears its
 * callback slot 0. Outside states 0-2 (a set-up step) it runs
 * RedrawSetupTextAndLowerPreview, else AnimateEditorPanel; then AnimateEditorControl,
 * 021fbc8c, HideEditorPanelWithMotion. Deactivates sceneControlC84 and the
 * toolbar buttons, hides every view and set-up panel, clears bit 0 of
 * panel22F28.flags40, plays sound 0xDF and stops sound29E0. */
void BeginEditorPanelCloseTransition(MicrogameEditor *editor) {
    s16 y;
    s32 state;
    s32 closingSetup;

    state = editor->state.current;
    closingSetup = 1;
    if (state == 0) {
        closingSetup = 0;
    }
    if (state == 1) {
        closingSetup = 0;
    }
    if (state == 2) {
        closingSetup = 0;
    }
    editor->control.flags |= CONTROL_BUSY;
    SetEditorInputMode2(editor);
    switch (editor->state.current) {
    case 10:
    case 21:
    case 23:
    case 35:
    case 46:
    case 48:
    case 53:
    case 66:
        y = GetEditorToolbarOffset(editor);
        MoveWidgetToAbsolutePositionAlt(&editor->objectInfoPanel, 0x100, (s32) y, 8U, 4);
        SetAnimationCallback(&editor->objectInfoPanel, 0, gNoCallback);
        break;
    }
    if (closingSetup != 0) {
        RedrawSetupTextAndLowerPreview(editor);
    } else {
        AnimateEditorPanel(editor);
    }
    AnimateEditorControl(editor);
    target_021fbc8c(editor, 1, closingSetup);
    HideEditorPanelWithMotion(editor);
    SetAnimationActive(&editor->sceneControlC84, 0);
    SetAnimationActive(&editor->controls2AC8[0], 0);
    SetAnimationActive(&editor->controls2AC8[1], 0);
    SetAnimationActive(&editor->controls2AC8[2], 0);
    SetAnimationActive(&editor->controls2AC8[4], 0);
    SetAnimationActive(&editor->controls2AC8[5], 0);
    SetAnimationActive(&editor->controls2AC8[6], 0);
    SetAnimationActive(&editor->controls2AC8[7], 0);
    SetAnimationActive(&editor->controls2AC8[8], 0);
    SetAnimationActive(&editor->controls2AC8[17], 0);
    SetAnimationActive(&editor->controls2AC8[19], 0);
    SetAnimationActive(&editor->controls2AC8[20], 0);
    SetAnimationActive(&editor->controls2AC8[21], 0);
    SetAnimationActive(&editor->controls2AC8[22], 0);
    SetAnimationActive(&editor->controls2AC8[13], 0);
    SetAnimationActive(&editor->controls2AC8[11], 0);
    SetAnimationActive(&editor->controls2AC8[9], 0);
    SetAnimationActive(&editor->controls2AC8[11], 0);
    SetAnimationActive(&editor->controls2AC8[9], 0);
    SetAnimationActive(&editor->controls2AC8[28], 0);
    SetAnimationActive(&editor->controls2AC8[29], 0);
    SetAnimationActive(&editor->controls2AC8[23], 0);
    SetAnimationActive(&editor->controls2AC8[24], 0);
    SetAnimationActive(&editor->controls2AC8[25], 0);
    SetControlVisibility(&editor->controls2AC8[26], 0);
    SetControlVisibility(&editor->controls2AC8[27], 0);
    SetControlVisibility(&editor->firstTabPanel, 0);
    SetControlVisibility(&editor->objectPanel, 0);
    SetControlVisibility(&editor->rulePanel, 0);
    SetControlVisibility(&editor->panel21678, 0);
    editor->panel22F28.flags40 &= ~1;
    SetControlVisibility(&editor->optionPanel, 0);
    SetControlVisibility(&editor->rowPanel, 0);
    SetControlVisibility(&editor->timePanel, 0);
    SetControlVisibility(&editor->timeRangePanel, 0);
    SetControlVisibility(&editor->artPanel, 0);
    SetControlVisibility(&editor->artPlaybackPanel, 0);
    SetControlVisibility(&editor->positionPanel, 0);
    SetControlVisibility(&editor->areaPanel, 0);
    SetControlVisibility(&editor->directionPanel, 0);
    SetControlVisibility(&editor->speedPanel, 0);
    PlaySoundEffect(editor->soundEffects, SOUND_PANEL_CLOSE);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
}
