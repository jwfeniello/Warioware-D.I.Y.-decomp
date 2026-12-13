/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMakerImportCost ov012_021e5ff8_usa_AnimateSelectedSlotCapacity
#define DrawNumber target_02037970
#define gSaveManagerHigh target_021cad24
#define GetFreeObjectTileCount target_0203135c
#define CountArtBlocks target_02031200
#define PlaySoundEffect target_02005ba4
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gMakerWorkGame[], gSaveManagerHigh[];
extern int gMakerObject;
u16 GetFreeObjectTileCount(u8 *game);
int CountArtBlocks(u8 *game, int object, int animation);
void PlaySoundEffect(void *sound, int effect), CopyTilemap(void *layer, int x, int y, MakerTilemap *tiles),
    DrawNumberAlt(void *layer, int x, int y, int value, int digits, int palette),
    DrawNumber(void *layer, int x, int y, int value, int digits, int palette);
}

/* Frames the count waits after the last block before it ends. */
#define COUNT_END_FRAMES 30

/* Animation callback of the import's count window: moves one art block
 * per frame (the timer of `counter`, 20.12) from the cost to the spent
 * capacity, with a sound every other block, and returns 1 once the count
 * has run COUNT_END_FRAMES frames past the last block. */
extern "C" int CountMakerImportCost(MicrogameMaker *scene, MakerList *counter) {
  int moved = counter->timer >> 12;
  u16 points = GetFreeObjectTileCount(gMakerWorkGame);
  int cost = 0;
  for (int i = 0; i < MAKER_ANIMATIONS; i++)
    if (scene->importAnimations[i])
      cost += CountArtBlocks(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET), gMakerObject, i);
  if (moved <= cost && (moved & 1))
    PlaySoundEffect(scene->sound, MAKER_SOUND_COUNT);
  if (moved > cost)
    moved = cost;
  BgLayer *layer = &gBgLayers[1]; /* gMainBg1 */
  CopyTilemap(layer, COUNT_X, COUNT_Y, &scene->spendTiles);
  DrawNumberAlt(layer, COUNT_POINTS, COUNT_ROW, points - moved, 3, COUNT_PALETTE);
  DrawNumber(layer, COUNT_COST, COUNT_ROW, cost - moved, 3, COUNT_PALETTE);
  DrawNumber(layer, COUNT_RESULT, COUNT_ROW, points - cost, 3, COUNT_PALETTE);
  return counter->timer >= (cost + COUNT_END_FRAMES) * 4096;
}
