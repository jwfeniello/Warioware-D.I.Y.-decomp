#include "wwdiy/menu_ui.h"

void PlaySoundEffect();
void PlaceDisplayObjectAt();
void MoveDisplayObjectToObject();
void target_0203c8e4();            /* MoveKeyboardCursor */

/* KEYBOARD_HANDLER_CELL: moves the cursor to the text cell pressed. */
void PressKeyboardCell(Keyboard *keyboard, MenuSprite *cell) {
    keyboard->cursorIndex = cell->id;
    target_0203c8e4(keyboard, 0);
    PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_CELL);
}

/* The cell the cursor is on, as an address: the index comes first, as in
 * the retail code. */
#define CURSOR_CELL(keyboard) ((keyboard)->cursorIndex * (int)sizeof(MenuSprite) + (int)(keyboard)->cells)

/* Puts the cursor on its text cell, at once or sliding there in 8 frames. */
void MoveKeyboardCursor(Keyboard *keyboard, int atOnce) {
    if (atOnce != 0) {
        PlaceDisplayObjectAt(&keyboard->cursor, CURSOR_CELL(keyboard));
        return;
    }
    MoveDisplayObjectToObject(&keyboard->cursor, CURSOR_CELL(keyboard), 8, 4);
}
