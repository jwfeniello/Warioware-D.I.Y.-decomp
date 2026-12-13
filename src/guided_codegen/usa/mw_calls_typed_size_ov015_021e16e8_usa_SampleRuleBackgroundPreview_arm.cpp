/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBackgroundArea ov015_021e16e8_usa_SampleRuleBackgroundPreview
#define GetTiledPixelAddress_0200811c target_0200811c
#define GetOffset100 target_02031490
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
extern "C" {
u8 *GetOffset100(u8 *game), *GetTiledPixelAddress_0200811c(u8 *pixels, int x, int y, int widthTiles);
void SetCanvasPixel(CanvasSurface *, int, int, u8);
}
/* The background is 192 x 128 pixels, 24 tiles wide, 4 bits a pixel. */
#define BACKGROUND_WIDTH_TILES 24

/* Copies an area of the game's background into `canvas`, taking every
 * `step`-th pixel (1 full size, 2 half size), from the canvas's clip
 * origin (clipLeft, clipTop) on. Does nothing for step 0 or a game
 * without background. */
extern "C" void CopyBackgroundArea(
    JobEditor *editor, u8 *game, CanvasSurface *canvas, int x, int y, int width, int height, int step) {
  if (!step)
    return;
  u8 *pixels = GetOffset100(game);
  if (!pixels)
    return;
  int left = canvas->clipLeft, top = canvas->clipTop;
  int columns = width / step, rows = height / step;
  for (int row = 0; row < rows; row++) {
    for (int column = 0; column < columns; column++) {
      int sourceX = column * step + x;
      u8 color;
      /* Two pixels a byte, the even one in the low nibble. */
      if (sourceX & 1)
        color = *GetTiledPixelAddress_0200811c(pixels, sourceX, y + row * step, BACKGROUND_WIDTH_TILES) >> 4;
      else
        color = *GetTiledPixelAddress_0200811c(pixels, sourceX, y + row * step, BACKGROUND_WIDTH_TILES) & 15;
      SetCanvasPixel(canvas, left + column, top + row, color);
    }
  }
}
