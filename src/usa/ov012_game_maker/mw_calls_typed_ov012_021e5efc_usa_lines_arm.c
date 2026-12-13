/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerImportCostWindow ov012_021e5efc_usa_lines
#define DrawNumber target_02037970
#define CountArtBlocks target_02031200
#define GetFreeObjectTileCount target_0203135c
#define gSaveManagerHigh target_021cad24
#define CopyTilemap target_02008fe0
#define gMainBg1 target_021a0ae4
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern u16 CountArtBlocks(void *game, s32 object, s32 animation);
extern u16 GetFreeObjectTileCount(void *game);
extern s32 gMakerObject;
extern u8 gMakerWorkGame[];
extern u8 gSaveManagerHigh[];
extern void CopyTilemap(unsigned int layer, s32 x, s32 y, MakerTilemap *tiles);
extern void DrawNumber(unsigned int layer, s32 x, s32 y, s32 value, s32 digits, s32 palette);

/* The layer is passed as an integer: as a pointer the compiler loads its
 * address again for each call and the code differs. */
#define MAIN_BG1 ((unsigned int)&gMainBg1)

/* Draws the count window of an object import: the free art capacity of
 * the game being edited, the art blocks of the animations marked "Gimme"
 * and what is left after the import. */
void DrawMakerImportCostWindow(MicrogameMaker *scene)
{
  u16 points;
  s32 cost;
  s32 animation;

  points = GetFreeObjectTileCount(gMakerWorkGame);
  cost = 0;
  animation = 0;
  do {
    if (scene->importAnimations[animation] != 0) {
      cost = cost + CountArtBlocks(*(void **)(gSaveManagerHigh + MAKER_GAME_OFFSET), gMakerObject, animation);
    }
    animation = animation + 1;
  } while (animation < MAKER_ANIMATIONS);
  CopyTilemap(MAIN_BG1, COUNT_X, COUNT_Y, &scene->spendTiles);
  DrawNumber(MAIN_BG1, COUNT_POINTS, COUNT_ROW, points, 3, COUNT_PALETTE);
  DrawNumber(MAIN_BG1, COUNT_COST, COUNT_ROW, cost, 3, COUNT_PALETTE);
  DrawNumber(MAIN_BG1, COUNT_RESULT, COUNT_ROW, points - cost, 4, COUNT_PALETTE);
}
