/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSpritePixelOpaque main_02032e90_usa_IsSpritePixelOpaque
/* NAMES END */
typedef unsigned char u8;

extern "C" int IsSpritePixelOpaque(u8 *sprite, int x, int y) {
  int pixel = 0;
  if (!*(void **)(sprite + 0xc8))
    return pixel;
  u8 *data = *(u8 **)(sprite + 0x110);
  if (!data)
    return pixel;
  switch (*(int *)(sprite + 0x114)) {
  case 0:
    pixel =
        data[(x >> 3) * 32 + ((x & 7) >> 1) + (y >> 3) * 32 * 2 + (y & 7) * 4];
    break;
  case 1:
    pixel =
        data[(x >> 3) * 32 + ((x & 7) >> 1) + (y >> 3) * 32 * 4 + (y & 7) * 4];
    break;
  case 2: {
    pixel = data[(x >> 3) * 32 + ((x & 7) >> 1) + ((y >> 3) << 5) * 6 +
                 (y & 7) * 4];
    break;
  }
  case 3:
    pixel =
        data[(x >> 3) * 32 + ((x & 7) >> 1) + (y >> 3) * 32 * 8 + (y & 7) * 4];
    break;
  }
  return ((x & 1) ? (pixel >> 4) : (pixel & 15)) != 0;
}
