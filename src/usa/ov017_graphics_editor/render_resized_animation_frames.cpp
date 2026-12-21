typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
int GetSpriteTileNumber(void *);
void InitObjectFrameCanvas(GraphicsSurface *, int), WritePackedTileRegion(GraphicsSurface *, u8 *),
    BlitTiled4bppToCanvas(GraphicsSurface *, int, int, u8 *, int, int),
    UploadSpriteTilesToVram(int, u8 *, int, int, int);
/* The frame count of animation (object, animation) and the size of an object. */
int GetObjectArtFrameCount(u8 *, int, int);
u8 GetObjectSize(u8 *, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
}

/* Draws every frame of the shown animation (selectorObject, animation)
 * into animationPreviews[frame] as a picture of object size `size`: a
 * frame of that size is unpacked as it is, a frame of another size is
 * placed at (x, y) in it (its (n + 1) * 2 tiles square). Each picture is
 * sent to the sprite tiles of previewFrameSprites[frame]. */
extern "C" void RenderResizedAnimationFrames(GraphicsObjectMenu *menu, int size, int x, int y) {
  int count, tile;
  u8 **owner = &gSaveManagerHigh.game;
  int extent;
  int i;
  count = GetObjectArtFrameCount(*owner, menu->selectorObject, menu->animation);
  for (i = 0; i < count; i++) {
    /* previewFrameSprites from its byte address: the member form folds the
     * image offset into the array address and compiles differently. */
    tile = (unsigned short)GetSpriteTileNumber(((GraphicsWidget *)((u8 *)menu + 0xb3e8))[i].image);
    GraphicsSurface *picture = &menu->animationPreviews[i];
    InitObjectFrameCanvas(picture, size);
    u8 sourceSize = GetObjectSize(*owner, menu->selectorObject);
    if (size == sourceSize) {
      WritePackedTileRegion(picture, GetObjectFrameTiles_02031498(*owner, menu->selectorObject,
                                                                  menu->animation, i));
    } else {
      extent = (sourceSize + 1) * 2;
      BlitTiled4bppToCanvas(picture, x, y,
                            GetObjectFrameTiles_02031498(*owner, menu->selectorObject, menu->animation, i),
                            extent, extent);
    }
    int tileOffset = tile << 7;
    UploadSpriteTilesToVram(GRAPHICS_SPRITE_VRAM, menu->animationPreviews[i].pixels, tileOffset,
                            menu->animationPreviews[i].size, 0);
  }
}
