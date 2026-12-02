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
extern Layer target_021a0ad0[];
int target_02009c9c(unsigned);
void target_02008e20(Layer *, int);
void target_02009940(Layer *, int, int, unsigned short, int, int);
void target_020097fc(Layer *, int, int, unsigned short, int, int);
void target_020098a8(Layer *, int, int, unsigned short, int, int);
void target_02009770(Layer *, int, int, unsigned short, int, int);
}

extern "C" void
main_020169b0_usa_DrawTileGraphicToLayers(Sprite *s, int x, int y,
                                          unsigned palette, unsigned char clear,
                                          int flipX, int flipY) {
  if (s->flags & 8)
    return;
  if ((s->flags & 0x30) == 0x30) {
    {
      Layer *layer =
          &target_021a0ad0[target_02009c9c((s->flags & ~0x30) | 0x10)];
      if (clear)
        target_02008e20(layer, 0);
      layer->dirty = 1;
      if (flipX && flipY)
        target_02009940(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipX)
        target_020097fc(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipY)
        target_020098a8(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else
        target_02009770(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
    }
    {
      Layer *layer =
          &target_021a0ad0[target_02009c9c((s->flags & ~0x30) | 0x20)];
      if (clear)
        target_02008e20(layer, 0);
      layer->dirty = 1;
      if (flipX && flipY)
        target_02009940(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipX)
        target_020097fc(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else if (flipY)
        target_020098a8(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
      else
        target_02009770(layer, x, y, (palette << 12) | s->tile,
                        s->graphic->width, s->graphic->height);
    }
  } else {
    Layer *layer = &target_021a0ad0[target_02009c9c(s->flags)];
    if (clear)
      target_02008e20(layer, 0);
    layer->dirty = 1;
    if (flipX && flipY)
      target_02009940(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
    else if (flipX)
      target_020097fc(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
    else if (flipY)
      target_020098a8(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
    else
      target_02009770(layer, x, y, (palette << 12) | s->tile, s->graphic->width,
                      s->graphic->height);
  }
}
