/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollBoardScreens ov005_021fbbb4_usa_UpdateTransferViewOffsets
#define gScreens target_020c94f4
#define ClampStoreValue target_021f384c
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
void ClampStoreValue(int *, int, int);
}

/* Step of the paper on the board: scrolls main BG2 and BG3, the page's text
 * and picture, along with the list as it slides. The NinSoft Store scrolls
 * its screens itself. */
extern "C" void ScrollBoardScreens(CenterScene *scene, MenuSprite *list) {
  if (MENU_CONTROL_BITS(&scene->storeList)->visible || MENU_CONTROL_BITS(&scene->bioList)->visible)
    return;
  int x = -list->motionX;
  int y = -list->motionY;
  ClampStoreValue(&y, -192, 192);
  ClampStoreValue(&x, -255, 255);
  gScreens[SCREEN_MAIN].bgScroll[2][0] = x;
  gScreens[SCREEN_MAIN].bgScroll[2][1] = y;
  gScreens[SCREEN_MAIN].bgScroll[3][0] = x;
  gScreens[SCREEN_MAIN].bgScroll[3][1] = y;
}
