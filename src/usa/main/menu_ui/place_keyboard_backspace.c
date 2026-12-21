#include "wwdiy/menu_ui.h"

/* Places the backspace button by layout: (21, 150) on the full keyboard,
 * (40, 108) on the number layout. */
void PlaceKeyboardBackspace(Keyboard *keyboard) {
    if (keyboard->layout == KEYBOARD_LAYOUT_FULL) {
        keyboard->backspaceButton.x = 0x15;
        keyboard->backspaceButton.y = 0x96;
    } else {
        keyboard->backspaceButton.x = 0x28;
        keyboard->backspaceButton.y = 0x6c;
    }
}
