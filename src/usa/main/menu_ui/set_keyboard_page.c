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
