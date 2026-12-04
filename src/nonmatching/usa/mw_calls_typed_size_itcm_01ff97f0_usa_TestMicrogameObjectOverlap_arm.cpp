typedef unsigned char u8;
typedef unsigned long long Mask;
extern "C" int target_02030fec(u8 *, int);
static inline int pixel(int position) {
  return (position + 0x10000000) / 4096 - 65536;
}

extern "C" int itcm_01ff97f0_usa_TestMicrogameObjectOverlap(u8 *a, u8 *game,
                                                            u8 *b,
                                                            int allFrames) {
  int sizeA = (target_02030fec(game, *(int *)(a + 0x50)) + 1) * 16;
  int sizeB = (target_02030fec(game, *(int *)(b + 0x50)) + 1) * 16;
  int ax = pixel(*(int *)(a + 8)), bx = pixel(*(int *)(b + 8)),
      ay = pixel(*(int *)(a + 12)), by = pixel(*(int *)(b + 12));
  int dx = -((ax - sizeA / 2) - (bx - sizeB / 2));
  int dy = -((ay - sizeA / 2) - (by - sizeB / 2));
  int bottom = (ay + sizeA / 2) - (by + sizeB / 2);
  if (dx >= sizeA)
    return 0;
  if (((ax + sizeA / 2) - (bx + sizeB / 2)) >= sizeA)
    return 0;
  if (dy >= sizeA)
    return 0;
  if (bottom >= sizeA)
    return 0;
  int top = dy;
  if (top < 0)
    top = 0;
  if (bottom < 0)
    bottom = 0;
  int frameA = allFrames ? 4 : *(int *)(a + 0x60),
      frameB = allFrames ? 4 : *(int *)(b + 0x60);
  Mask *rowsA = (Mask *)(a + 0xf0 + *(int *)(a + 0x54) * 0xa00 + frameA * 512);
  Mask *rowsB = (Mask *)(b + 0xf0 + *(int *)(b + 0x54) * 0xa00 + frameB * 512);
  {
    int i = top;
    for (;;) {
      if (!(i < sizeA - bottom))
        break;
      if (dx >= 0) {
        if (rowsA[i] & (rowsB[i - dy] << dx))
          return 1;
      } else if (rowsA[i] & (rowsB[i - dy] >> (-dx)))
        return 1;
      ++i;
    }
  }
  return 0;
}