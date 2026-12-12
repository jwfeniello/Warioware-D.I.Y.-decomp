/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorPreviewControls ov019_021e422c_usa_m2c_sweep_sp2p4_aggregate_s
#define SetControlVisibility target_0200ea20
#define RestartMicrogameRuntime target_01ff9d5c
#define PositionObjectSpriteOverlays target_02033068
#define gNoCallback target_020bfc00
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

M2C_UNK RestartMicrogameRuntime();
M2C_UNK SetControlVisibility();
M2C_UNK PositionObjectSpriteOverlays();
extern EditorCallback gNoCallback;   /* the empty callback */

/* Restarts the preview runtime, repositions the overlays of every object
 * sprite on the stage display, hides control 6 of the group at 0x6488, shows
 * the first-tab panel only on tab 0, ends the panel transition and clears
 * the scene's finish callback. */
void ResetEditorPreviewControls(MicrogameEditor *editor) {
    s32 showFirstTab;
    s32 object;

    RestartMicrogameRuntime(&editor->runtime);
    object = 0;
    do {
        PositionObjectSpriteOverlays(&editor->stageDisplay.sprites[object]);
        object += 1;
    } while (object < EDITOR_OBJECTS);
    SetControlVisibility(&editor->controls6488[6], 0);
    if (editor->tab == 0) {
        showFirstTab = 1;
    } else {
        showFirstTab = 0;
    }
    SetControlVisibility(&editor->firstTabPanel, showFirstTab);
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
    editor->control.onFinish = gNoCallback;
}
