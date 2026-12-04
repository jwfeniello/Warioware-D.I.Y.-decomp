typedef unsigned char u8;
typedef unsigned long long Mask;
extern "C" int target_02030fec(u8 *, int);

extern "C" int itcm_01ff9700_usa_TestObjectPixelAtPoint(u8 *object, u8 *game,
                                                        int x, int y) {
  int side = (target_02030fec(game, *(int *)(object + 0x50)) + 1) * 16;
  int px = (*(int *)(object + 8) + 0x10000000) / 4096 - 65536;
  int py = (*(int *)(object + 12) + 0x10000000) / 4096 - 65536;
  int col = -((px - side / 2) - x);
  int row = -((py - side / 2) - y);
  if (row < 0)
    return 0;
  if (col < 0)
    return 0;
  if (row >= side)
    return 0;
  if (col >= side)
    return 0;
  Mask *rows = (Mask *)(object + 0xf0 + *(int *)(object + 0x54) * 0xa00 +
                        *(int *)(object + 0x60) * 512);
  Mask bit = 1ULL << col;
  Mask occupied = rows[row];
  int hit = 1;
  if (!(occupied & bit))
    hit = 0;
  return hit;
}
