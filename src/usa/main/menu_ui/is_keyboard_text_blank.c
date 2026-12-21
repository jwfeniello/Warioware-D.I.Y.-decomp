#include "wwdiy/menu_ui.h"
typedef int s32;
typedef unsigned char u8;

/* Prototypes without parameter lists, as the matched code was compiled. */
s32 GetUtf8SequenceLength();
s32 IsEmptyKeyboardCell();
s32 IsBlankChar();

/* Returns 1 if the text being typed is blank: no character other than
 * spaces (IsBlankChar) before its first empty cell (IsEmptyKeyboardCell) or the
 * end of `length`. The GetUtf8SequenceLength result is not used. */
s32 IsKeyboardTextBlank(Keyboard *keyboard)
{
  s32 cell;
  for (cell = 0; cell < keyboard->length; cell += 1)
  {
    GetUtf8SequenceLength(keyboard->text[cell]);
    if (IsEmptyKeyboardCell(keyboard, keyboard->text[cell]) != 0)
    {
      return 1;
    }
    if (IsBlankChar(keyboard, keyboard->text[cell]) == 0)
    {
      return 0;
    }
  }

  return 1;
}
