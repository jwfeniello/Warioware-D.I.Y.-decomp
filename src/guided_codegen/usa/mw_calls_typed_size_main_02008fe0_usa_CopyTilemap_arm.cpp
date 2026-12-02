typedef unsigned short u16;
struct Tilemap {
  char pad[10];
  u16 width, height, format;
};
extern "C" {
u16 *target_020099ec(Tilemap *, unsigned, unsigned);
unsigned target_0200967c(Tilemap *, unsigned, unsigned);
void target_020094f0(Tilemap *, unsigned, unsigned, unsigned);
}

extern "C" void main_02008fe0_usa_CopyTilemap(Tilemap *dst, unsigned x,
                                              unsigned y, Tilemap *src) {
  for (unsigned j = 0; j < src->height; j++) {
    if (j + y >= dst->height)
      break;
    for (unsigned i = 0; i < src->width; i++) {
      if (i + x >= dst->width)
        break;
      unsigned tile = target_0200967c(src, i, j);
      target_020094f0(dst, i + x, j + y, tile);
    }
  }
}
