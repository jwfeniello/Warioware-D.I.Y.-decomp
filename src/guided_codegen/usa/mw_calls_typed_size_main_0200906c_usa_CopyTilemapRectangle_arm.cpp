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

extern "C" void main_0200906c_usa_CopyTilemapRectangle(Tilemap *dst, unsigned x,
                                                       unsigned y, unsigned w,
                                                       unsigned h, Tilemap *src,
                                                       unsigned sx,
                                                       unsigned sy) {
  if (w > dst->width - x)
    w = dst->width - x;
  if (h > dst->height - y)
    h = dst->height - y;
  for (unsigned j = 0; j < h; j++)
    for (unsigned i = 0; i < w; i++) {
      unsigned tile = target_0200967c(src, sx + i, sy + j);
      target_020094f0(dst, i + x, j + y, tile);
    }
}
