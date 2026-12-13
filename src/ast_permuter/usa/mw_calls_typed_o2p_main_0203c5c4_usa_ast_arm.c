/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawKeyboardText main_0203c5c4_usa_ast
#define IsBlankChar target_0203ce5c_a2
#define InitCanvasSurface target_01ff82f0_a3
#define FillCanvas target_01ff8398_a2
#define DrawKeyboardGlyph target_0203c3c8_a8
#define MoveKeyboardCursor target_0203c8e4_a2
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

extern int IsBlankChar(void *, u8 *);
extern void InitCanvasSurface(CanvasSurface *, int, unsigned int);
extern void FillCanvas(CanvasSurface *, int);
/* (keyboard, sprite, clear, pressed face, image, font, &text, queue): draws
 * the next character of `text` into the sprite's characters. */
extern void DrawKeyboardGlyph(Keyboard *, MenuSprite *, int, int, CanvasSurface *, int *, u8 **, u8);
extern void MoveKeyboardCursor(Keyboard *, int);

/* Redraws every cell of the text with `font` (queued to VRAM), puts the
 * cursor after the last non-blank cell (on it if it is the last cell) and
 * moves the cursor sprite there. */
void DrawKeyboardText(Keyboard *keyboard, int *font)
{
  unsigned int cell;
  CanvasSurface *image;
  u8 *text;
  for (cell = 0; ((int) cell) < keyboard->length; cell = cell + 1)
  {
    image = &keyboard->cellImages[cell];
    InitCanvasSurface(image, 2, 2);
    FillCanvas(image, 0);
    text = keyboard->text[cell];
    if (IsBlankChar(keyboard, text) == 0)
    {
      if (!(cell == (keyboard->length - 1U)))
      {
        keyboard->cursorIndex = cell + 1;
      }
      else
      {
        keyboard->cursorIndex = cell;
      }
    }
    DrawKeyboardGlyph(keyboard, &keyboard->cells[cell], 1, 0, image, font, &text, 1);
  }

  MoveKeyboardCursor(keyboard, 1);
  return;
}
