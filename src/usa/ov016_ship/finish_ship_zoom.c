#include "wwdiy/ship_screen.h"

void SlideShipList(ShipScreen *, ShipList *, int);
void SetShipPageWindow(ShipScreen *, int);

/* Called when the zoom reached its target: back at 1.0 the preview slides
 * in again; at 2.0 (the description page) sub BG0 replaces BG3. Then the
 * window is set for nextPage. */
void FinishShipZoom(ShipScreen *ship) {
  ScreenSettings *context = gScreens;

  if (ship->zoomTarget == SHIP_ZOOM_NORMAL) {
    SlideShipList(ship, &ship->previewList, 1);
  } else {
    context[SCREEN_SUB].layers = (context[SCREEN_SUB].layers | SCREEN_LAYER_BG0) & ~SCREEN_LAYER_BG3;
  }
  SetShipPageWindow(ship, ship->nextPage);
}
