/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetShipPageWindow ov016_021e4064_usa_ConfigureSceneDisplayWindow
#define gScreens target_020c94f4
#define SetCaseClipRect target_02042ad8
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
void SetCaseClipRect(ShipCase *, int, int, int, int);
}
/* Words of gScreens (as ints) for the sub screen's window, gScreens[1]
 * + 0xD4..0x114 (not named in wwdiy/scene.h yet): the rectangle in
 * pixels, the layers inside and outside it (DISPCNT bits as in
 * ScreenSettings.layers, 0x20 probably the colour effect) and whether it
 * is on. */
#define WINDOW_LEFT 127
#define WINDOW_TOP 128
#define WINDOW_RIGHT 129
#define WINDOW_BOTTOM 130
#define WINDOW_INSIDE 135
#define WINDOW_OUTSIDE 141
#define WINDOW_ENABLED 143

/* Sets the sub screen's window for a page: on the package, logo and lock
 * pages (and the intro) a 96 x 72 frame at (80, 56) shows every layer and
 * outside it BG0-BG3; on the description page a 192 x 144 frame at
 * (32, 24), outside BG0, BG1 and BG3, also given to the package case;
 * otherwise no window. */
extern "C" void SetShipPageWindow(ShipScreen *ship, int page) {
  int *window = (int *)gScreens;
  switch (page) {
  case SHIP_PAGE_START:
  case SHIP_PAGE_PACKAGE:
  case SHIP_PAGE_LOGO:
  case SHIP_PAGE_LOCK:
    window[WINDOW_ENABLED] = 1;
    window[WINDOW_INSIDE] = 31;
    window[WINDOW_OUTSIDE] = 15;
    window[WINDOW_LEFT] = 80;
    window[WINDOW_RIGHT] = 176;
    window[WINDOW_TOP] = 56;
    window[WINDOW_BOTTOM] = 128;
    break;
  case SHIP_PAGE_DESCRIPTION:
    window[WINDOW_ENABLED] = 1;
    window[WINDOW_INSIDE] = 31;
    window[WINDOW_OUTSIDE] = 11;
    window[WINDOW_LEFT] = 32;
    window[WINDOW_RIGHT] = 224;
    window[WINDOW_TOP] = 24;
    window[WINDOW_BOTTOM] = 168;
    SetCaseClipRect(&ship->packageCase, 32, 224, 24, 168);
    break;
  default:
    window[WINDOW_ENABLED] = 0;
    break;
  }
}
