/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsBlankChar main_0203ce5c_usa_IsBlankChar
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

/* 1 when a keyboard text cell (KEYBOARD_CELL_BYTES UTF-8 bytes, wwdiy/
 * menu_ui.h) is blank: empty, a space, or the ideographic space U+3000
 * (E3 80 80). The keyboard argument is not used. */
extern "C" s32 IsBlankChar(void *keyboard, u8 *cell)
{
    if (cell[0] == 0 && cell[1] == 0 && cell[2] == 0) {
        return 1;
    }
    if (cell[0] == ' ' && cell[1] == 0 && cell[2] == 0) {
        return 1;
    }
    if (cell[0] == 0xe3 && cell[1] == 0x80 && cell[2] == 0x80) {
        return 1;
    }
    return 0;
}
