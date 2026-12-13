/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsKeyboardOriginalBlank main_0203cdd0_usa_ast
#define GetUtf8SequenceLength target_020011ec
#define IsCharNull3 target_0203ce38
#define IsBlankChar target_0203ce5c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef int s32;

/* Prototypes without parameter lists, as the matched code was compiled. */
s32 GetUtf8SequenceLength();
s32 IsCharNull3();
s32 IsBlankChar();

/* Returns 1 if the keyboard's starting text (`original`) is blank, the
 * same test as ValidateTextEditorLines over all KEYBOARD_CELLS cells. */
s32 IsKeyboardOriginalBlank(Keyboard *keyboard)
{
  s32 cell;
  for (cell = 0; cell < KEYBOARD_CELLS; cell += 1)
  {
    GetUtf8SequenceLength(keyboard->original[cell]);
    if (IsCharNull3(keyboard, keyboard->original[cell]) != 0)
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
