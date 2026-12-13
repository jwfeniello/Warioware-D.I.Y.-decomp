/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetKeyboardText main_0203b3d0_usa_WriteEditedText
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

/* Writes the text being typed to `out` as a UTF-8 string: a blank text
 * becomes the starting text again (unless allowBlank), empty cells inside
 * the length become spaces, trailing blank cells are dropped, and
 * three-byte characters are left out. Changes `text` in place. */
extern "C" void GetKeyboardText(Keyboard *keyboard, u8 *out) {
  if (!keyboard->allowBlank && IsKeyboardTextBlank(keyboard)) {
    for (int i = 0; i < KEYBOARD_CELLS; ++i)
      for (int j = 0; j < KEYBOARD_CELL_BYTES; ++j)
        keyboard->text[i][j] = keyboard->original[i][j];
  }
  for (int i = 0; i < keyboard->length; ++i) {
    if (!keyboard->text[i][0]) {
      keyboard->text[i][0] = ' ';
      keyboard->text[i][1] = 0;
      keyboard->text[i][2] = 0;
    }
  }
  for (int i = keyboard->length - 1; i >= 0; --i) {
    if (!IsBlankChar(keyboard, keyboard->text[i]))
      break;
    for (int j = 0; j < KEYBOARD_CELL_BYTES; ++j)
      keyboard->text[i][j] = 0;
  }
  for (int i = 0; i < keyboard->length; ++i) {
    int count = GetUtf8SequenceLength(keyboard->text[i]);
    if (count >= 3)
      continue;
    if (count == 0) {
      *out = 0;
      break;
    }
    for (int j = 0; j < count; ++j)
      *out++ = keyboard->text[i][j];
  }
  *out = 0;
}
