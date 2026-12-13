/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShelfPageTab main_0203e504_usa_state_callback
#define gKeyInput target_020c975c
#define ClampInt_0203e654 target_0203e654
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);

/* gKeyInput: word 0 probably the held buttons; valid while byte 0x78 is set. */
extern "C" u8 gKeyInput[];
extern "C" void ClampInt_0203e654(int *value, int low, int high),
    PlaySoundEffect(void *sound, short id),
    MoveSpriteToObjectPos(void *sprite, void *target, int frames, int curve),
    MoveWidgetToAbsolutePositionAlt(void *control, short x, short y, int frames, int curve);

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
  MoveSpriteToObjectPos(&shelf->buttons[SHELF_BUTTON_MARKER], tab, 8, 4);
  MoveWidgetToAbsolutePositionAlt(&shelf->strip, (short)(-shelf->page * SHELF_PAGE_WIDTH), -2, 8, 4);
  shelf->hoverTimer = 0;
  if (*(Callback *)&shelf->onPageChange && shelf->list.receiver)
    (((Receiver *)shelf->list.receiver)->*(*(Callback *)&shelf->onPageChange))(shelf);
}
