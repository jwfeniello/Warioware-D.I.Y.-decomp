typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern u8 gMainBg1[]; /* the tilemap the summary is drawn into */
extern GraphicsAppState gSaveManagerHigh;
extern unsigned short GetFreeObjectTileCount();
extern void DrawNumber();

/* Draws the tile cost summary: tilemaps[3] when `spend` is set, else
 * tilemaps[4], at (3, 5), then the free object tiles, `tiles` and the
 * result, free - tiles when spending and free + tiles otherwise. */
void DrawObjectTileCostSummary(GraphicsObjectMenu *menu, int spend, unsigned int tiles) {
  int free;
  int result;
  GraphicsImageC *tilemap;

  free = GetFreeObjectTileCount(gSaveManagerHigh.game);
  if (spend != 0)
    result = free - tiles;
  else
    result = free + tiles;
  u8 *layer = gMainBg1;
  if (spend != 0)
    tilemap = &menu->tilemaps[3];
  else
    tilemap = &menu->tilemaps[4];
  CopyTilemap(layer, 3, 5, tilemap);
  DrawNumber(layer, 9, 7, free, 3, 15);
  DrawNumber(layer, 17, 7, tiles, 3, 15);
  DrawNumber(layer, 25, 7, result, 4, 15);
}
