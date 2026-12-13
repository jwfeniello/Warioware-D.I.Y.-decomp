/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetKeyboardPage main_0203b2b8_usa_ghidra_stack
#define DrawKeyboardKeys target_0203c1b8
#define UpdateKeyboardPageTabs target_0203c72c
/* NAMES END */
#include "wwdiy/menu_ui.h"

extern void DrawKeyboardKeys(Keyboard *);
extern void UpdateKeyboardPageTabs(Keyboard *);

/* Shows key page `page` (at most KEYBOARD_MAX_PAGE): redraws the keys and
 * the page tabs. */
void SetKeyboardPage(Keyboard *keyboard, int page)
{
  keyboard->page = page;
  if (KEYBOARD_MAX_PAGE < page) {
    keyboard->page = KEYBOARD_MAX_PAGE;
  }
  DrawKeyboardKeys(keyboard);
  UpdateKeyboardPageTabs(keyboard);
}
