#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);


#define HELD_BUTTONS() (gKeyInput[0x78] ? *(int *)gKeyInput : 0)

/* Shelf page tab press handler (SHELF_HANDLER_PAGE_TAB): unless a page
 * button is held, turns to the tab's page (its id), playing the tab's
 * press sound plus 1 when moving forward, moves the marker onto the tab
 * and scrolls the strip, then runs the scene's onPageChange. */
extern "C" void PressShelfPageTab(Shelf *shelf, MenuSprite *tab) {
  if (HELD_BUTTONS() & (SHELF_KEYS_NEXT | SHELF_KEYS_PREVIOUS))
    return;
  int page = tab->id;
  int count = shelf->pageCount;
  if (page >= count)
    return;
  ClampInt_0203e654(&page, 0, count - 1);
  int old = shelf->page;
  if (page == old)
    return;
  int forward = (page >= old);
  shelf->page = page;
  short sound = tab->layout->pressSound;
  if (sound != MENU_NO_SOUND)
    PlaySoundEffect(shelf->list.sound, (short)(sound + forward));
  MoveDisplayObjectToObject(&shelf->buttons[SHELF_BUTTON_MARKER], tab, 8, 4);
  MoveDisplayObjectTo(&shelf->strip, (short)(-shelf->page * SHELF_PAGE_WIDTH), -2, 8, 4);
  shelf->hoverTimer = 0;
  if (*(Callback *)&shelf->onPageChange && shelf->list.receiver)
    (((Receiver *)shelf->list.receiver)->*(*(Callback *)&shelf->onPageChange))(shelf);
}
