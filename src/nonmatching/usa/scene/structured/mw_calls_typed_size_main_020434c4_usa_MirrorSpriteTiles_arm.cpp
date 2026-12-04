typedef unsigned char u8;
extern "C" void target_020955c4(const u8 *, u8 *, unsigned),
    target_02095568(int, u8 *, unsigned);
extern "C" void
main_020434c4_usa_MirrorSpriteTiles(u8 *dest, const u8 *src, int leftOffset,
                                    int rightOffset, int middleOffset,
                                    int sourceLeft, int sourceRight, u8 width) {
  if (width > 3)
    target_020955c4(src + sourceLeft + 32, dest + middleOffset, 32);
  const u8 *readLeft = src + sourceLeft;
  const u8 *readRight = src + sourceRight + 3;
  u8 *right = dest + rightOffset + 3;
  u8 *left = dest + leftOffset;
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x += 2) {
      *left = 0;
      *right = 0;
      u8 b = *readRight--;
      *left++ = ((b & 15) << 4) | ((b & 240) >> 4);
      b = *readLeft++;
      *right-- = ((b & 15) << 4) | ((b & 240) >> 4);
    }
    readRight += 8;
    right += 8;
  }
  int tail = width % 8;
  if (tail > 0) {
    int tiles = 8 - tail;
    target_02095568(0, dest + leftOffset - tiles * 32, tiles * 32);
  }
}
