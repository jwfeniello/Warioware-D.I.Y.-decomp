/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateAnimationCopyCost ov017_021fcde8_usa_AnimateObjectEditorCapacity
#define gGraphicsMenuObject target_021a2c64
#define DrawNumber target_02037970
#define gGraphicsMenuAnimation target_021a2ba0
#define gGraphicsSelectorObject target_021a2ba4
#define gSaveWriteRecord target_021cb850
#define gMainBg1 target_021a0ae4
#define GetFreeObjectTileCount target_0203135c
#define CountObjectAnimations target_02031408
#define CountArtBlocks target_02031200
#define GetObjectArtFrameCount target_02031458
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* destination object and animation of the copy */
extern int gGraphicsSelectorObject;                  /* object copied from */
extern u8 *gSaveWriteRecord;  /* the current game: GraphicsAppState.game of 021cad24 */
extern u8 gMainBg1[]; /* the tilemap the cost summary is drawn into */
int GetFreeObjectTileCount(u8 *), CountObjectAnimations(u8 *, int),
    CountArtBlocks(u8 *, int, int);
/* Returns the frame count of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int);
void CopyTilemap(u8 *, int, int, GraphicsImageC *), DrawNumber(u8 *, int, int, int, int, int),
    DrawNumberAlt(u8 *, int, int, int, int, int), PlaySoundEffect(GraphicsSound *, int);
}

#define SOUND_COUNT 39
#define COST_END_DELAY 30 /* frames shown after the count */

/* Animated form of DrawObjectEditorCapacity (table entry 104), run every
 * frame with the control whose timer counts the frames: counts the copy's
 * cost off the available tiles, one per frame, with sound 39 on every
 * other one. Returns 1 from 30 frames after the count on. Unlike
 * DrawObjectEditorCapacity it does not recompute frameCost. */
extern "C" int AnimateAnimationCopyCost(GraphicsObjectMenu *menu, GraphicsWidget *clock) {
  int frame;
  int available;
  u8 **const game = &gSaveWriteRecord;
  int cost;
  frame = clock->timer >> 12;
  available = GetFreeObjectTileCount(*game);
  if (CountObjectAnimations(*game, gGraphicsMenuObject) == 1)
    available += CountArtBlocks(*game, gGraphicsMenuObject, gGraphicsMenuAnimation);
  cost = GetObjectArtFrameCount(*game, gGraphicsSelectorObject, menu->animation) * (menu->frameCost);
  if (frame <= cost && (frame & 1))
    PlaySoundEffect(&menu->soundEffects, SOUND_COUNT);
  if (frame > cost)
    frame = cost;
  u8 *const layer = gMainBg1;
  CopyTilemap(layer, 3, 5, &menu->tilemaps[3]);
  DrawNumberAlt(layer, 9, 7, available - frame, 3, 15);
  DrawNumber(layer, 17, 7, cost - frame, 3, 15);
  DrawNumber(layer, 25, 7, available - cost, 3, 15);
  return clock->timer >= (cost + COST_END_DELAY) * 4096;
}
