typedef unsigned char u8;
struct Surface {
  u8 pad[12];
  int tilesPerRow;
  u8 misc[4];
  unsigned short expanded, unused;
  int left, right, top, bottom;
};
extern "C" u8 *target_020080c8(Surface *, int, int);

extern "C" void target_01ff89bc(Surface *, int, int, u8);

extern "C" void itcm_01ff8f88_usa_DrawScaledTileMask(Surface *s,
                                                     const u8 *bitmap, u8 clear,
                                                     u8 ink, int step) {
  int left = s->left / 8, right = s->right / 8, top = s->top / 8,
      bottom = s->bottom / 8;
  target_020080c8(s, s->left, s->top);
  int width = (right - left) * 8, height = (bottom - top) * 8,
      stride = width * step / 8;
  for (int y = 0; y < height; ++y) {
    int x = 0;
    for (;;) {
      if (!(x < width))
        break;
      int sy = y * step, sx = x * step;
      int index = (sy & 7) + ((sx & ~7) + (sy & ~7) * stride);
      int color = ((bitmap[index] << (sx & 7)) & 128) ? ink : clear;
      target_01ff89bc(s, x + left * 8, y + top * 8, (u8)color);
      ++x;
    }
  }
}