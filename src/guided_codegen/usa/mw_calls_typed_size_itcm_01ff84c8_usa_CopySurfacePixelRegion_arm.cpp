typedef unsigned char u8;
extern "C" {
u8 target_01ff8a38(u8 *, int, int);
void target_01ff89bc(u8 *, int, int, u8);
}

extern "C" void itcm_01ff84c8_usa_CopySurfacePixelRegion(u8 *dest, int x, int y,
                                                         unsigned width,
                                                         unsigned height,
                                                         u8 *source, int sx,
                                                         int sy) {
  for (int row = 0; row < height; ++row)
    for (int col = 0; col < width; ++col)
      target_01ff89bc(dest, x + col, y + row,
                      (u8)target_01ff8a38(source, sx + col, sy + row));
}
