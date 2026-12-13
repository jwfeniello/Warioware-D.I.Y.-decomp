/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetKeyboardResult main_0203b55c_usa_WriteEditedText
#define IsKeyboardTextBlank target_0203cd60
#define IsBlankChar target_0203ce5c
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
int IsKeyboardTextBlank(Keyboard *), IsBlankChar(Keyboard *, u8 *),
    GetUtf8SequenceLength(u8 *);
}

/* Writes the accepted text (`result`) to `out` as a UTF-8 string, the
 * way the scenes read the keyboard after OK: if the typed text is blank
 * (and not allowBlank), the starting text is used; empty cells inside the
 * length become spaces, trailing blank cells are dropped, and three-byte
 * characters are left out unless `allowLong`. Changes `result` in place. */
extern "C" void GetKeyboardResult(Keyboard *keyboard, u8 *out,
                                         int allowLong) {
  if (!keyboard->allowBlank && IsKeyboardTextBlank(keyboard)) {
    for (int i = 0; i < KEYBOARD_CELLS; ++i)
      for (int j = 0; j < KEYBOARD_CELL_BYTES; ++j)
        keyboard->result[i][j] = keyboard->original[i][j];
  }
  for (int i = 0; i < keyboard->length; ++i) {
    if (!keyboard->result[i][0]) {
      keyboard->result[i][0] = ' ';
      keyboard->result[i][1] = 0;
      keyboard->result[i][2] = 0;
    }
  }
  for (int i = keyboard->length - 1; i >= 0; --i) {
    if (!IsBlankChar(keyboard, keyboard->result[i]))
      break;
    for (int j = 0; j < KEYBOARD_CELL_BYTES; ++j)
      keyboard->result[i][j] = 0;
  }
  for (int i = 0; i < keyboard->length; ++i) {
    int count = GetUtf8SequenceLength(keyboard->result[i]);
    if (!allowLong && count >= 3)
      continue;
    if (count == 0) {
      *out = 0;
      break;
    }
    for (int j = 0; j < count; ++j)
      *out++ = keyboard->result[i][j];
  }
  *out = 0;
}
