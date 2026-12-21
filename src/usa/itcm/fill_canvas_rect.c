#include "wwdiy/canvas.h"

extern void SetCanvasPixel(CanvasSurface *surface, int x, int y, int color);

/* Fills a width x height rectangle of the surface at (x, y) with `color`,
 * pixel by pixel (so the clip rectangle applies). */
void  FillCanvasRect(CanvasSurface *surface, int x, int y, unsigned int width, unsigned int height, int color)
{
  unsigned int row;
  unsigned int column;

  for ( row = 0; row < height; ++row )
  {
    for ( column = 0; column < width; ++column )
      SetCanvasPixel(surface, x + column, y + row, color);
  }
}
