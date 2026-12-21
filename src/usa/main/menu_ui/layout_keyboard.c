#include "wwdiy/menu_ui.h"

extern void DrawKeyboardKeys(Keyboard *);
extern void UpdateKeyboardPageTabs(Keyboard *);
/* (keyboard, x, y): places the text cells from (x, y) by layout. */
extern void PlaceKeyboardCells(Keyboard *, int, int);
extern void MoveKeyboardCursor(Keyboard *, int);
extern void PlaceKeyboardBackspace(Keyboard *);
extern void UpdateKeyboardOkButton(Keyboard *);

/* Sets the keyboard's layout and text length (at most KEYBOARD_CELLS),
 * draws the keys, places the text cells from (x, y), moves the cursor
 * sprite to the cursor's cell, updates the page tabs, places the backspace
 * button and enables or disables OK. */
void LayoutKeyboard(Keyboard *keyboard, int layout, int length, int x, int y)
{
  keyboard->length = length;
  if (KEYBOARD_CELLS < length) {
    keyboard->length = KEYBOARD_CELLS;
  }
  keyboard->layout = layout;
  DrawKeyboardKeys(keyboard);
  PlaceKeyboardCells(keyboard, x, y);
  MoveKeyboardCursor(keyboard, 1);
  UpdateKeyboardPageTabs(keyboard);
  PlaceKeyboardBackspace(keyboard);
  UpdateKeyboardOkButton(keyboard);
}
