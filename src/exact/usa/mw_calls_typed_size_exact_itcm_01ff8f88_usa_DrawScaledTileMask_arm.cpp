/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScaledTileMask itcm_01ff8f88_usa_DrawScaledTileMask
#define GetTilePixelAddress target_020080c8
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned char u8;
struct Surface {
  u8 pad[12];
  int tilesPerRow;
  u8 misc[4];
  unsigned short expanded, unused;
  int left, right, top, bottom;
};
extern "C" u8 *GetTilePixelAddress(Surface *, int, int);

extern "C" void SetCanvasPixel(Surface *, int, int, u8);

extern "C" void DrawScaledTileMask(Surface *s,
                                                     const u8 *bitmap, u8 clear,
                                                     u8 ink, int step) {
  int left = s->left / 8, right = s->right / 8, top = s->top / 8,
      bottom = s->bottom / 8;
  GetTilePixelAddress(s, s->left, s->top);
  int width = (right - left) * 8, height = (bottom - top) * 8,
      stride = width * step / 8;
  for (int y = 0; y < height; ++y) {
    int x;
    int sy = y * step;
    int row = (sy & ~7) * stride;
    int sub = sy & 7;
    for (x = 0; x < width; ++x) {
      int sx = x * step;
      unsigned index = sub + ((sx & ~7) + row);
      u8 bit = (bitmap[index] << (sx & 7)) & 128;
      SetCanvasPixel(s, x + left * 8, y + top * 8, bit ? ink : clear);
    }
  }
}
