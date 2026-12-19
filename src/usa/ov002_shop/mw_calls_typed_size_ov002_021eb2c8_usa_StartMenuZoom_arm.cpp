/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMenuZoom ov002_021eb2c8_usa_StartMenuZoom
#define gShopBoothZoomX target_021ed36c
#define gShopBoothZoomY target_021ed37c
#define StartMenuZoom_data_021ed2c4 target_021ed2c4
#define StartMenuZoom_data_021ed39c target_021ed39c
#define SetMenuZoomScale target_021eb3fc
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* The main screen's ScreenSettings (wwdiy/scene.h) with the two words that
 * type does not name: 0xA4 and 0xA8, probably the centre of the BG zoom. */
struct ZoomScreen {
  int pad[4];
  unsigned flags;                        /* 0x10 ScreenSettings.layers */
  int rest[36];
  int centerX, centerY;                  /* 0xA4, 0xA8 */
};
extern "C" {
extern int gShopBooth, gShopOption;
/* ov002 data: the zoom centres. data_ov002_021ed36c / 021ed37c: x and y
 * of each booth seen from the home view, {20, 236, 19, 236} and
 * {20, 20, 156, 156}; StartMenuZoom_data_021ed2b8 / 021ed2c4: x and y of each
 * option in a booth, {225, 32, 128} and {32, 32, 128}; StartMenuZoom_data_021ed38c /
 * 021ed39c: an offset per booth, {0, 0, 0, -96} and {0, 0, 56, 34}. */
extern int gShopBoothZoomX[], gShopBoothZoomY[], target_021ed2b8[], StartMenuZoom_data_021ed2c4[],
    target_021ed38c[], StartMenuZoom_data_021ed39c[];
void SetMenuZoomScale(ShopScene *);
}

/* Starts a zoom of the main screen from `current` to `target` (20.12) in
 * steps of an eighth of the distance (UpdateShopFrame steps it), applies
 * the current scale, and sets the zoom centre: for `mode` 1 on booth
 * gShopBooth as seen from the home view, for 2 and 3 on option
 * gShopOption of the booth. Other modes keep the centre. */
extern "C" void StartMenuZoom(ShopScene *scene, int target, int current, int mode) {
  ZoomScreen *display = (ZoomScreen *)&gScreens[SCREEN_MAIN];
  scene->zoomTarget = target;
  scene->zoom = current;
  scene->zoomStep = (scene->zoomTarget - scene->zoom) / 8;
  SetMenuZoomScale(scene);
  switch (mode) {
  case 1: {
    int i = gShopBooth;
    if (i < 0 || i >= SHOP_BOOTHS)
      return;
    display->centerX = gShopBoothZoomX[i];
    display->centerY = gShopBoothZoomY[i];
    break;
  }
  case 2:
  case 3: {
    int j = gShopOption;
    if (j < 0 || j >= SHOP_BOOTH_OPTIONS)
      return;
    int x = target_021ed2b8[j];
    int y = StartMenuZoom_data_021ed2c4[j];
    display->centerX = x + target_021ed38c[gShopBooth];
    display->centerY = y + StartMenuZoom_data_021ed39c[gShopBooth];
    break;
  }
  }
}
