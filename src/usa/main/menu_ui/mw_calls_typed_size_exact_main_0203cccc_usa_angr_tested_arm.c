/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetKeyboardKeyString main_0203cccc_usa_angr
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Messages (bank 0) holding the keys of each page, one character per key;
 * GetKeyboardKeyString picks one. */
#define MESSAGE_KEYS_PAGE0 26           /* + page in KEYBOARD_LAYOUT_FULL */
#define MESSAGE_KEYS_ALTERNATE_PAGE0 29 /* pages 0 and 1 with alternateKeys */
#define MESSAGE_KEYS_ALTERNATE_PAGE1 30
#define MESSAGE_KEYS_NUMBERS 31         /* KEYBOARD_LAYOUT_NUMBERS */

extern int GetMessageString(int *, int);
extern int gMessageBank;

/* Returns the string of the keys the keyboard shows: message 26 + page on
 * the full keyboard, 31 on the number layout; with alternateKeys set,
 * pages 0 and 1 use messages 29 and 30 instead (on either layout). */
int GetKeyboardKeyString(Keyboard *keyboard)
{
    int r;
    if (keyboard->layout == KEYBOARD_LAYOUT_FULL)
        r = GetMessageString(&gMessageBank, keyboard->page + MESSAGE_KEYS_PAGE0);
    else
        r = GetMessageString(&gMessageBank, MESSAGE_KEYS_NUMBERS);
    if (keyboard->alternateKeys) {
        if (keyboard->page == 0)
            return GetMessageString(&gMessageBank, MESSAGE_KEYS_ALTERNATE_PAGE0);
        if (keyboard->page == 1)
            return GetMessageString(&gMessageBank, MESSAGE_KEYS_ALTERNATE_PAGE1);
    }
    return r;
}
