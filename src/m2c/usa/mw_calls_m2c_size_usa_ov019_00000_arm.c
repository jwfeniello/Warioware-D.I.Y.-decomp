/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorFlagAndResetCursor ov019_021e02f4_usa_m2c
/* NAMES END */
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

/* Sets whether the cursor is shown; hiding it also moves the cursor of the
 * stage display to (-1, -1). */
void SetEditorFlagAndResetCursor(MicrogameEditor *editor, s8 shown) {
    editor->cursorShown = shown;
    if (shown == 0) {
        editor->stageDisplay.cursorX = -1;
        editor->stageDisplay.cursorY = -1;
    }
}
