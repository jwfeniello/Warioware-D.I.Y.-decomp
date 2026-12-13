/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsKeyboardTextBlank main_0203cd60_usa_related_routine
#define GetUtf8SequenceLength target_020011ec
#define IsCharNull3 target_0203ce38
#define IsBlankChar target_0203ce5c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef int s32;
typedef unsigned char u8;

/* Prototypes without parameter lists, as the matched code was compiled. */
s32 GetUtf8SequenceLength();
s32 IsCharNull3();
s32 IsBlankChar();

/* Returns 1 if the text being typed is blank: no character other than
 * spaces (IsBlankChar) before its first empty cell (IsCharNull3) or the
 * end of `length`. The GetUtf8SequenceLength result is not used. */
s32 IsKeyboardTextBlank(Keyboard *keyboard)
{
  s32 cell;
  for (cell = 0; cell < keyboard->length; cell += 1)
  {
    GetUtf8SequenceLength(keyboard->text[cell]);
    if (IsCharNull3(keyboard, keyboard->text[cell]) != 0)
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
