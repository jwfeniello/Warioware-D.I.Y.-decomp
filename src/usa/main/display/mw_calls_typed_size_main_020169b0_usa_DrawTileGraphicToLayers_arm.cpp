/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MapTileLayerToBg main_020169b0_usa_DrawTileGraphicToLayers
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapRange target_02008e20
#define FillTilemapSequenceFlipXY target_02009940
#define FillTilemapSequenceFlipX target_020097fc
#define FillTilemapSequenceFlipY target_020098a8
#define FillTilemapSequence target_02009770
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/scene.h"

extern "C" {
int GetBackgroundLayerIndex(unsigned int target);
void FillTilemapRange(BgLayer *, int value);
/* Write width x height tile numbers counting up from `first` (palette in
 * bits 12-15) at (x, y), flipped as named. */
void FillTilemapSequenceFlipXY(BgLayer *, int x, int y, unsigned short first, int width, int height);
void FillTilemapSequenceFlipX(BgLayer *, int x, int y, unsigned short first, int width, int height);
void FillTilemapSequenceFlipY(BgLayer *, int x, int y, unsigned short first, int width, int height);
void FillTilemapSequence(BgLayer *, int x, int y, unsigned short first, int width, int height);
}

/* Shows a tile layer on its BG: writes the surface's tiles (widthTiles x
 * heightTiles, numbered from `tile`, with `palette`) into the BG's tilemap
 * at tile (x, y), flipped if asked, after clearing the whole tilemap when
 * `clear` is set, and marks the tilemap for copying (BgLayer.visible). A
 * layer on both engines is written to the same BG of each. OBJ layers are
 * left alone. The four calls are repeated per engine as in the retail
 * code. */
extern "C" void MapTileLayerToBg(const CanvasTileLayer *tiles, int x, int y,
                                        unsigned palette, unsigned char clear,
                                        int flipX, int flipY) {
  if (tiles->target & GRAPHICS_OBJ)
    return;
  if ((tiles->target & CANVAS_TARGET_ENGINES) == CANVAS_TARGET_ENGINES) {
    {
      BgLayer *layer = &gBgLayers[GetBackgroundLayerIndex(
          (tiles->target & ~CANVAS_TARGET_ENGINES) | GRAPHICS_MAIN_ENGINE)];
      if (clear)
        FillTilemapRange(layer, 0);
      layer->visible = 1;
      if (flipX && flipY)
        FillTilemapSequenceFlipXY(layer, x, y, (palette << 12) | tiles->tile,
                                  tiles->surface->widthTiles, tiles->surface->heightTiles);
      else if (flipX)
        FillTilemapSequenceFlipX(layer, x, y, (palette << 12) | tiles->tile,
                                 tiles->surface->widthTiles, tiles->surface->heightTiles);
      else if (flipY)
        FillTilemapSequenceFlipY(layer, x, y, (palette << 12) | tiles->tile,
                                 tiles->surface->widthTiles, tiles->surface->heightTiles);
      else
        FillTilemapSequence(layer, x, y, (palette << 12) | tiles->tile,
                            tiles->surface->widthTiles, tiles->surface->heightTiles);
    }
    {
      BgLayer *layer = &gBgLayers[GetBackgroundLayerIndex(
          (tiles->target & ~CANVAS_TARGET_ENGINES) | GRAPHICS_SUB_ENGINE)];
      if (clear)
        FillTilemapRange(layer, 0);
      layer->visible = 1;
      if (flipX && flipY)
        FillTilemapSequenceFlipXY(layer, x, y, (palette << 12) | tiles->tile,
                                  tiles->surface->widthTiles, tiles->surface->heightTiles);
      else if (flipX)
        FillTilemapSequenceFlipX(layer, x, y, (palette << 12) | tiles->tile,
                                 tiles->surface->widthTiles, tiles->surface->heightTiles);
      else if (flipY)
        FillTilemapSequenceFlipY(layer, x, y, (palette << 12) | tiles->tile,
                                 tiles->surface->widthTiles, tiles->surface->heightTiles);
      else
        FillTilemapSequence(layer, x, y, (palette << 12) | tiles->tile,
                            tiles->surface->widthTiles, tiles->surface->heightTiles);
    }
  } else {
    BgLayer *layer = &gBgLayers[GetBackgroundLayerIndex(tiles->target)];
    if (clear)
      FillTilemapRange(layer, 0);
    layer->visible = 1;
    if (flipX && flipY)
      FillTilemapSequenceFlipXY(layer, x, y, (palette << 12) | tiles->tile,
                                tiles->surface->widthTiles, tiles->surface->heightTiles);
    else if (flipX)
      FillTilemapSequenceFlipX(layer, x, y, (palette << 12) | tiles->tile,
                               tiles->surface->widthTiles, tiles->surface->heightTiles);
    else if (flipY)
      FillTilemapSequenceFlipY(layer, x, y, (palette << 12) | tiles->tile,
                               tiles->surface->widthTiles, tiles->surface->heightTiles);
    else
      FillTilemapSequence(layer, x, y, (palette << 12) | tiles->tile,
                          tiles->surface->widthTiles, tiles->surface->heightTiles);
  }
}
