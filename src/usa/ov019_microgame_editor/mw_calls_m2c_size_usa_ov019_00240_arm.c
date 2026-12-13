/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearEditorControlsDirtyFlag ov019_022036c0_usa_m2c
#define ShowEditorModeButtons ov019_02203680_usa_m2c
#define DrawSelectedObjectName_021f16f0 target_021f16f0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

 DrawSelectedObjectName_021f16f0();

/* Clears CONTROL_ENABLED on the first two top-bar buttons. The loop keeps
 * the generated shape (pointer to the button, then the counter step between
 * the load and the store); a plain for loop allocates registers differently. */
void ClearEditorControlsDirtyFlag(MicrogameEditor *editor) {
    EditorControl *button;
    u8 flags;
    int i;

    i = 0;
    do {
        button = editor->topBarButtons + i;
        flags = button->inputFlags;
        i += 1;
        button->inputFlags = flags & ~CONTROL_ENABLED;
    } while (i < 2);
}

/* Draws the selected object's name, then sets CONTROL_ENABLED on the first
 * two top-bar buttons (same loop shape as above). */
void ShowEditorModeButtons(MicrogameEditor *editor) {
    EditorControl *button;
    u8 flags;
    int i;

    DrawSelectedObjectName_021f16f0();
    i = 0;
    do {
        button = editor->topBarButtons + i;
        flags = button->inputFlags;
        i += 1;
        button->inputFlags = (flags & ~CONTROL_ENABLED) | CONTROL_ENABLED;
    } while (i < 2);
}
