#include "wwdiy/menu_ui.h"
typedef int s32;

/* Prototypes without parameter lists, as the matched code was compiled. */
s32 GetUtf8SequenceLength();
s32 IsEmptyKeyboardCell();
s32 IsBlankChar();

/* Returns 1 if the keyboard's starting text (`original`) is blank, the
 * same test as ValidateTextEditorLines over all KEYBOARD_CELLS cells. */
s32 IsKeyboardOriginalBlank(Keyboard *keyboard)
{
  s32 cell;
  for (cell = 0; cell < KEYBOARD_CELLS; cell += 1)
  {
    GetUtf8SequenceLength(keyboard->original[cell]);
    if (IsEmptyKeyboardCell(keyboard, keyboard->original[cell]) != 0)
    {
      return 1;
    }
    if (IsBlankChar(keyboard, keyboard->original[cell]) == 0)
    {
      return 0;
    }
  }

  return 1;
}
