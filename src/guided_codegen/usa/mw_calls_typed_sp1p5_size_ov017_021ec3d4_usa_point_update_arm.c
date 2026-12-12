/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseFramePicker ov017_021ec3d4_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

/* Entry 34 of the callback table: ShowGraphicsEditorMainControls. */
#define CALLBACK_SHOW_MAIN_CONTROLS 34

extern GraphicsCallback target_02202600[]; /* the callback table */
void ShowControlWithParams(void *, s32, s32, s32, s8);
void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);

/* Press handler of picker button [34] while an animation is picked: closes
 * the frame picker. Starts the grid control animation with
 * ShowGraphicsEditorMainControls as its end callback (the table entry
 * with the this adjustment of the scene's control at 0x38). */
void CloseFramePicker(GraphicsEditor *editor, GraphicsWidget *button) {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    ShowControlWithParams(editor->gridControl, 2, 0x10, 0x10, 1);
    {
        GraphicsCallback callback = target_02202600[CALLBACK_SHOW_MAIN_CONTROLS];
        callback.thisAdjust -= 0x70;
        editor->gridControlCallback = callback;
    }
}
