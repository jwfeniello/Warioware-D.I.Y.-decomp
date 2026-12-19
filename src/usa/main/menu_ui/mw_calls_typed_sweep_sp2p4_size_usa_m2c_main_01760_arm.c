/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearKeyboardText main_0203ca04_usa_m2c_sweep_sp2p4_natural_s
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Empties the keyboard's text and the text it was opened with, and puts the
 * cursor on the first cell. (The goto and the address of each byte are
 * written as they are because a plain loop compiles differently.) */
void ClearKeyboardText(Keyboard *keyboard) {
    int cell;
    int byte;
    Keyboard *at;

    cell = 0;
    keyboard->cursorIndex = 0;
    do {
        byte = 0;
next_byte:
        at = (Keyboard *)((unsigned char *)keyboard + (cell * KEYBOARD_CELL_BYTES) + byte);
        at->text[0][0] = 0;
        byte += 1;
        at->original[0][0] = 0;
        if (byte < KEYBOARD_CELL_BYTES) {
            goto next_byte;
        }
        cell += 1;
    } while (cell < KEYBOARD_CELLS);
}
