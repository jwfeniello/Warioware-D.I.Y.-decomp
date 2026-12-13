/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitLessonCursorShown ov019_022066d8_usa_tables
#define gSaveManagerHigh target_021cad24
#define gLessonShowsCursor target_02208a1c
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern s32 gSaveManagerHigh;
/* One byte per lesson: nonzero when the lesson shows the stage cursor. */
extern u8 gLessonShowsCursor[];

/* The lesson number (0-based), read from data_021cad24 + 0xB54. */
#define LESSON_NUMBER (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB54))

/* Sets cursorShown from the current lesson's byte of data_02208a1c; when
 * it is 0 the stage cursor (stageDisplay.cursorX/Y) is also put at -1. */
void InitLessonCursorShown(MicrogameEditor *editor) {
    if (gLessonShowsCursor[LESSON_NUMBER] != 0) {
        editor->cursorShown = 1;
        return;
    }
    editor->cursorShown = 0;
    editor->stageDisplay.cursorX = -1;
    editor->stageDisplay.cursorY = -1;
}
