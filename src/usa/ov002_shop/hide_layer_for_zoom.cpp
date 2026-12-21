typedef unsigned char u8;
#include "wwdiy/shop.h"

/* Hides a main-screen layer for the zoom target: BG0 at 1.0, BG3 below
 * 1.0, none above. gScreens is read as words (word 4 is
 * ScreenSettings.layers): typed as ScreenSettings it compiles
 * differently. */
extern "C" void HideLayerForZoom(ShopScene *scene) {
  unsigned *p = (unsigned *)gScreens;
  int zoom = scene->zoomTarget;
  switch (zoom) {
  case SHOP_ZOOM_1X:
    p[4] &= ~(unsigned)SCREEN_LAYER_BG0;
    return;
  }
  if (zoom < SHOP_ZOOM_1X)
    p[4] &= ~(unsigned)SCREEN_LAYER_BG3;
}
