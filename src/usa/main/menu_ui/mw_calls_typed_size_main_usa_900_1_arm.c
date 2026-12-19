/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearKeyboardTypedText main_0203ca54_usa_typed
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Empties the keyboard's text and puts the cursor on the first cell. The
 * text it was opened with (`original`) stays, unlike in ClearKeyboardText. */
void ClearKeyboardTypedText(Keyboard *keyboard) {
    int cell = 0;
    int byte;

    keyboard->cursorIndex = 0;
    do {
        for (byte = 0; byte < KEYBOARD_CELL_BYTES; ++byte) {
            keyboard->text[cell][byte] = 0;
        }
        ++cell;
    } while (cell < KEYBOARD_CELLS);
}
