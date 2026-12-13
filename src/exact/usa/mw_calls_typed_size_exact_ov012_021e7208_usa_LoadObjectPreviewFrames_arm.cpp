/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadObjectPreviewFrames ov012_021e7208_usa_LoadObjectPreviewFrames
#define GetObjectSize target_02030fec
#define gSaveManagerHigh target_021cad24
#define IsObjectSlotUsed target_02030964
#define GetObjectArtFrameCount target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define GetSpriteTileNumber target_0200aa84
#define InitFramePreviewCanvas target_02035d60
#define WritePackedTileRegion target_01ff8bc4
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
u8 GetObjectSize(u8 *game, int object);
extern u8 gSaveManagerHigh[];
extern int gMakerObject;
int IsObjectSlotUsed(u8 *game, int object), GetObjectArtFrameCount(u8 *game, int object, int animation);
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int animation, int frame);
int GetSpriteTileNumber(u8 *image);
void InitFramePreviewCanvas(CanvasSurface *canvas, int size), WritePackedTileRegion(CanvasSurface *canvas, u8 *tiles),
    UploadSpriteTilesToVram(int target, u8 *pixels, int offset, int size, int);
}

/* The image of a sprite, added after the sprite's address: `->image`
 * folds 0xC8 into the array's base and the code differs. */
#define IMAGE_OF(sprite) ((u8 *)(sprite) + 0xC8)

/* MicrogameMaker.animationFrames; + 4 is CanvasSurface.pixels, + 8 its
 * size. */
#define FRAMES 0x24d8
MAKER_FIELD(MicrogameMaker, animationFrames, FRAMES);

/* Loads the previews of the object gMakerObject, if it is used: sizes the
 * four frame pictures for the object, then unpacks the first frame of
 * each animation that has frames into the next free picture and uploads
 * it to the tiles of that animation's preview sprite on the sub screen. */
extern "C" void LoadObjectPreviewFrames(MicrogameMaker *scene) {
  int animation;
  int picture;
  u8 **game = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  if (!IsObjectSlotUsed(*game, gMakerObject))
    return;
  int size = (u8)(GetObjectSize(*game, gMakerObject));
  for (int i = 0; i < MAKER_ANIMATIONS; i++)
    InitFramePreviewCanvas(&scene->animationFrames[i], size);
  animation = 0;
  for (picture = 0; animation < MAKER_ANIMATIONS; animation++) {
    if (GetObjectArtFrameCount(*game, gMakerObject, animation)) {
      /* animationFrames[picture] and its pixels and size, as byte offsets
       * from the scene in the retail order of the additions; written as
       * array elements the registers are allocated differently. */
      int offset = picture * sizeof(CanvasSurface);
      WritePackedTileRegion((CanvasSurface *)((u8 *)scene + FRAMES + offset),
                            GetObjectFrameTiles_02031498(*game, gMakerObject, animation, 0));
      UploadSpriteTilesToVram(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                              *(u8 **)(((u8 *)scene + picture * sizeof(CanvasSurface)) + FRAMES + 4),
                              (unsigned short)GetSpriteTileNumber(IMAGE_OF(&scene->animationPreviews[animation])) << 7,
                              *(int *)(((u8 *)scene + offset) + FRAMES + 8), 0);
      picture++;
    }
  }
}
