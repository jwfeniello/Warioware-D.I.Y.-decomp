typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* destination object and animation of the copy */
extern int gGraphicsSelectorObject;                  /* object copied from */
extern u8 *gSaveWriteRecord;  /* the current game: GraphicsAppState.game of 021cad24 */
extern u8 gMainBg1[]; /* the tilemap the cost summary is drawn into */
int GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *),
    CountObjectArts(u8 *, int), CountArtBlocks(u8 *, int, int);
/* Returns the frame count of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int);
void CopyTilemap(u8 *, int, int, GraphicsImageC *), DrawNumber(u8 *, int, int, int, int, int);
}

/* Draws the cost of copying the chosen animation of the source object
 * (021a2ba4) into the destination object (021a2c64): frameCost becomes the
 * destination's cells per frame; the tiles available are the free tiles,
 * plus those of the destination animation when it is the object's only
 * one (the copy replaces it); the cost is the source animation's frame
 * count times frameCost. Shows available, cost and the rest with
 * tilemaps[3]. */
extern "C" void DrawAnimationCopyCost(GraphicsObjectMenu *menu) {
  int available;
  u8 **const game = &gSaveWriteRecord;
  int cost;
  menu->frameCost = GetObjectFrameTileCount(*game, gGraphicsMenuObject);
  available = GetFreeObjectTileCount(*game);
  if (CountObjectArts(*game, gGraphicsMenuObject) == 1)
    available += CountArtBlocks(*game, gGraphicsMenuObject, gGraphicsMenuAnimation);
  cost = GetObjectArtFrameCount(*game, gGraphicsSelectorObject, menu->animation) * (menu->frameCost);
  u8 *const layer = gMainBg1;
  CopyTilemap(layer, 3, 5, &menu->tilemaps[3]);
  DrawNumber(layer, 9, 7, available, 3, 15);
  DrawNumber(layer, 17, 7, cost, 3, 15);
  DrawNumber(layer, 25, 7, available - cost, 3, 15);
}
