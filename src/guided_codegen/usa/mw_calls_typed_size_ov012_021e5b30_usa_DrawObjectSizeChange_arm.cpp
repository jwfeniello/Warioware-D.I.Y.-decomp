/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerObjectCostWindow ov012_021e5b30_usa_DrawObjectSizeChange
#define DrawNumber target_02037970
#define GetFreeObjectTileCount target_0203135c
#define CountObjectArtBlocks target_02031188
#define CopyTilemap target_02008fe0
#define gMainBg1 target_021a0ae4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 *MAKER_GAME_SYMBOL;
extern int gMakerArtItem;
int GetFreeObjectTileCount(u8 *game), CountObjectArtBlocks(u8 *game, int object);
void CopyTilemap(void *layer, int x, int y, MakerTilemap *tiles),
    DrawNumber(void *layer, int x, int y, int value, int digits, int palette);
}

/* Draws the count window of the object gMakerArtItem - 1: the free art
 * capacity, the object's art blocks (at least 1) and the capacity after
 * spending them (`spend`, spendTiles) or getting them back
 * (refundTiles). */
extern "C" void DrawMakerObjectCostWindow(MicrogameMaker *scene, int spend) {
  u8 **const game = &MAKER_GAME_SYMBOL;
  int points = GetFreeObjectTileCount((*game));
  int cost = CountObjectArtBlocks((*game), gMakerArtItem - 1);
  if (!cost)
    cost = 1;
  int result = spend ? points - cost : points + cost;
  BgLayer *const layer = &gMainBg1;
  CopyTilemap(layer, COUNT_X, COUNT_Y, spend ? &scene->spendTiles : &scene->refundTiles);
  DrawNumber(layer, COUNT_POINTS, COUNT_ROW, points, 3, COUNT_PALETTE);
  DrawNumber(layer, COUNT_COST, COUNT_ROW, cost, 3, COUNT_PALETTE);
  DrawNumber(layer, COUNT_RESULT, COUNT_ROW, result, 4, COUNT_PALETTE);
}
