#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
int GetBackgroundLayerIndex(int);
void FillTilemapSequence(BgLayer *, int, int, unsigned short, int, int);
}

/* Fills a rectangle of the case's BG layer (x, y in pixels; width and
 * height in tiles) with consecutive tiles from `tile` in `palette`. */
extern "C" void
MapCaseImage(CreationCase *box, int x, int y, int width,
                                          int height, u8 palette, int tile) {
  int layer = GetBackgroundLayerIndex(box->layer);
  FillTilemapSequence(&gBgLayers[layer], x / 8, y / 8,
                  tile | (palette << 12), width, height);
}
