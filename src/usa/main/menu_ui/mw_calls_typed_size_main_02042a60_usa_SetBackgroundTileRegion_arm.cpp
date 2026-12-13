/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBackgroundTileRegion main_02042a60_usa_SetBackgroundTileRegion
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapSequence target_02009770
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
int GetBackgroundLayerIndex(int);
void FillTilemapSequence(BgLayer *, int, int, unsigned short, int, int);
}

/* Fills a rectangle of the case's BG layer (x, y in pixels; width and
 * height in tiles) with consecutive tiles from `tile` in `palette`. */
extern "C" void
SetBackgroundTileRegion(CreationCase *box, int x, int y, int width,
                                          int height, u8 palette, int tile) {
  int layer = GetBackgroundLayerIndex(box->layer);
  FillTilemapSequence(&gBgLayers[layer], x / 8, y / 8,
                  tile | (palette << 12), width, height);
}
