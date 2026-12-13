/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsKeyboardTextFull main_0203cc40_usa_Function
#define IsBlankChar target_0203ce5c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef int s32;

extern "C" s32 IsBlankChar(Keyboard *keyboard, u8 *cell);

/* Returns 1 if every cell up to `length` holds a non-blank character, 0
 * otherwise (OK's condition in KEYBOARD_LAYOUT_NUMBERS). */
extern "C" s32 IsKeyboardTextFull(Keyboard *keyboard)
{
    s32 i;
    for (i = 0; i < keyboard->length; i++) {
        if (IsBlankChar(keyboard, keyboard->text[i]) != 0) {
            return 0;
        }
        for (s32 j = 0; j < KEYBOARD_CELL_BYTES; j++) {
            if (keyboard->text[i][j] != 0) {
                break;
            }
            if (j == 2) {
                return 0;
            }
        }
    }
    return 1;
}
