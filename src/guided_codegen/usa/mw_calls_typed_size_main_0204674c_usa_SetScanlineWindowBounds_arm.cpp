typedef unsigned char u8;
extern "C" void target_02046814(int *, int, int);

extern "C" void
main_0204674c_usa_SetScanlineWindowBounds(u8 *self, int radius, int x, int y,
                                          unsigned short halfWidth) {
  int left = x - halfWidth;
  target_02046814(&left, 0, 255);
  int right = x + halfWidth;
  target_02046814(&right, 1, 255);
  int top = y - radius, bottom = y + radius;
  if (top >= 0 && top < 192) {
    unsigned short *rows = (unsigned short *)(self + self[0xcb] * 384);
    (rows + top)[108] = ((unsigned)left << 24 >> 16) | (right & 255);
  }
  if (bottom >= 0 && bottom < 192) {
    unsigned short *rows = (unsigned short *)(self + self[0xcb] * 384);
    (rows + bottom)[108] = ((unsigned)left << 24 >> 16) | (right & 255);
  }
}
