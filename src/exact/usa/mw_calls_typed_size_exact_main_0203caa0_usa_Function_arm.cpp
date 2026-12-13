/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadKeyboardText main_0203caa0_usa_Function
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

extern "C" int GetUtf8SequenceLength(u8 *);

/* Copies the UTF-8 string `source` into both `text` and `original`, one
 * character per cell, up to `length` cells or the end of the string. */
extern "C" void LoadKeyboardText(Keyboard *keyboard, u8 *source) {
    for (int i = 0; i < keyboard->length; i++) {
        int j;
        int n = GetUtf8SequenceLength(source);
        if (n == 0)
            return;
        for (j = 0; j < n; j++) {
            u8 c = *source++;
            keyboard->text[i][j] = c;
            keyboard->original[i][j] = c;
        }
    }
}
