/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTileGraphicToLayers main_020169b0_usa_DrawTileGraphicToLayers
#define gBgLayers target_021a0ad0
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapRange target_02008e20
#define FillTilemapSequenceFlipXY target_02009940
#define FillTilemapSequenceFlipX target_020097fc
#define FillTilemapSequenceFlipY target_020098a8
#define FillTilemapSequence target_02009770
/* NAMES END */
struct Layer {
  char pad[16];
  unsigned char dirty, rest[3];
};
struct Graphic {
  char pad[12];
  int width, height;
};
struct Sprite {
  Graphic *graphic;
  unsigned flags;
  unsigned short tile;
};
extern "C" {
extern Layer gBgLayers[];
int GetBackgroundLayerIndex(unsigned);
void FillTilemapRange(Layer *, int);
void FillTilemapSequenceFlipXY(Layer *, int, int, unsigned short, int, int);
void FillTilemapSequenceFlipX(Layer *, int, int, unsigned short, int, int);
void FillTilemapSequenceFlipY(Layer *, int, int, unsigned short, int, int);
void FillTilemapSequence(Layer *, int, int, unsigned short, int, int);
}

extern "C" void
DrawTileGraphicToLayers(Sprite *s, int x, int y,
                                          unsigned palette, unsigned char clear,
                                          int flipX, int flipY) {
  if (s->flags & 8)
    return;
  if ((s->flags & 0x30) == 0x30) {
    {
      Layer *layer =
          &gBgLayers[GetBackgroundLayerIndex((s->flags & ~0x30) | 0x10)];
      if (clear)
        FillTilemapRange(layer, 0);
      layer->dirty = 1;
      if (flipX && flipY)
        FillTilemapSequenceFlipXY(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipX)
        FillTilemapSequenceFlipX(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipY)
        FillTilemapSequenceFlipY(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else
        FillTilemapSequence(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
    }
    {
      Layer *layer =
          &gBgLayers[GetBackgroundLayerIndex((s->flags & ~0x30) | 0x20)];
      if (clear)
        FillTilemapRange(layer, 0);
      layer->dirty = 1;
      if (flipX && flipY)
        FillTilemapSequenceFlipXY(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipX)
        FillTilemapSequenceFlipX(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipY)
        FillTilemapSequenceFlipY(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else
        FillTilemapSequence(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
    }
  } else {
    Layer *layer = &gBgLayers[GetBackgroundLayerIndex(s->flags)];
    if (clear)
      FillTilemapRange(layer, 0);
    layer->dirty = 1;
    if (flipX && flipY)
      FillTilemapSequenceFlipXY(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
    else if (flipX)
      FillTilemapSequenceFlipX(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
    else if (flipY)
      FillTilemapSequenceFlipY(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
    else
      FillTilemapSequence(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
  }
}
