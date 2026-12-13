/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScaledObjectFrame main_0202ce24_usa_DrawScaledObjectFrame
#define IsObjectSlotUsed target_02030964
#define GetObjectSize target_02030fec
#define GetTiledPixel4bpp target_0202ccb8
#define GetObjectFrameTiles_02031498 target_02031498
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int IsObjectSlotUsed(u8 *game, int object);
int GetObjectSize(u8 *game, int object);  // art size n
// Pixel (x, y) of 4-bit tiles laid out `widthTiles` tiles to a row.
int GetTiledPixel4bpp(u8 *tiles, int x, int y, int widthTiles);
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int art, int frame);
void SetCanvasPixel(CanvasSurface *canvas, int x, int y, int color);
}

// Copies the `width` x `height` pixel area at (left, top) of frame `frame` of
// art `art` of object `object` to `canvas`, shrunk `scale` times (every
// scale-th pixel), starting at the canvas's clip corner (clipLeft, clipTop).
extern "C" void DrawScaledObjectFrame(u8 *game, CanvasSurface *canvas, int object, int art,
                                      int frame, int left, int top, int width, int height,
                                      int scale) {
  if (!IsObjectSlotUsed(game, object) || !scale)
    return;
  u8 *tiles = GetObjectFrameTiles_02031498(game, object, art, frame);
  if (!tiles)
    return;
  int size = GetObjectSize(game, object);
  int x = canvas->clipLeft, y = canvas->clipTop;
  int w = width / scale, h = height / scale;
  int row = 0;
  int widthTiles = MICROGAME_ART_SIZE(size) / 8;
  for (; row < h; row++)
    for (int col = 0; col < w; col++) {
      int pixel = GetTiledPixel4bpp(tiles, left + col * scale, top + row * scale, widthTiles);
      SetCanvasPixel(canvas, x + col, y + row, pixel);
    }
}
