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

extern "C" void main_0200910c_usa_DrawTiledWindow(Tilemap *dst, unsigned x,
                                                  unsigned y, unsigned w,
                                                  unsigned h, Tilemap *src) {
  target_020094f0(dst, x, y, target_0200967c(src, 0, 0));
  target_020094f0(dst, x + w - 1, y, target_0200967c(src, src->width - 1, 0));
  target_020094f0(dst, x, y + h - 1, target_0200967c(src, 0, src->height - 1));
  target_020094f0(dst, x + w - 1, y + h - 1,
                  target_0200967c(src, src->width - 1, src->height - 1));
  for (unsigned i = 1; i < w - 1; i++) {
    target_020094f0(dst, x + i, y,
                    target_0200967c(src, 1 + i % (src->width - 2), 0));
    target_020094f0(
        dst, x + i, y + h - 1,
        target_0200967c(src, 1 + i % (src->width - 2), src->height - 1));
  }
  for (unsigned j = 1; j < h - 1; j++) {
    target_020094f0(dst, x, y + j,
                    target_0200967c(src, 0, 1 + j % (src->height - 2)));
    target_020094f0(
        dst, x + w - 1, y + j,
        target_0200967c(src, src->height - 1, 1 + j % (src->height - 2)));
  }
  for (unsigned j = 1; j < h - 1; j++)
    for (unsigned i = 1; i < w - 1; i++) {
      target_020094f0(dst, x + i, y + j,
                      target_0200967c(src, 1 + i % (src->width - 2),
                                      1 + j % (src->height - 2)));
    }
}
