/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BlitTiled4bppToCanvas itcm_01ff8cd0_usa_cache_types
#define GetTiledPixelAddress_0200811c target_0200811c
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
#include "wwdiy/canvas.h"

/* Address of the byte holding pixel (x, y) of 4-bit tile data that is
 * `widthTiles` tiles wide. Returned as an integer. */
extern int GetTiledPixelAddress_0200811c(const unsigned char *tiles, unsigned int x, int y, int widthTiles);
extern void SetCanvasPixel(CanvasSurface *surface, int x, int y, unsigned int color);

/* Draws 4-bit tile data of widthTiles x heightTiles tiles onto the surface
 * with its top left corner at (x, y), pixel by pixel (so the clip rectangle
 * applies). Even pixels are in the low nibble. */
void BlitTiled4bppToCanvas(CanvasSurface *surface, int x, int y, const unsigned char *tiles, int widthTiles, int heightTiles)
{
  int row;
  unsigned char *pair;
  unsigned int column;
  for (row = 0; row < (heightTiles * 8); row = row + 1)
  {
    for (column = 0; ((int) column) < (widthTiles * 8); column = column + 1)
    {
      if (!((column & 1) == 0))
      {
        pair = (unsigned char *) GetTiledPixelAddress_0200811c(tiles, column, row, widthTiles);
        SetCanvasPixel(surface, x + column, y + row, ((unsigned int)(*pair)) >> 4);
      }
      else
      {
        pair = (unsigned char *) GetTiledPixelAddress_0200811c(tiles, column, row, widthTiles);
        SetCanvasPixel(surface, x + column, y + row, (*pair) & 0xf);
      }
    }

  }

  return;
}
