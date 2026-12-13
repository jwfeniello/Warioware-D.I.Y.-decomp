/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasSurface itcm_01ff82f0_usa_ast
#define AllocWithFlags target_02002730
#define ReleaseImageBuffer target_01ff8364
/* NAMES END */
#include "wwdiy/canvas.h"

unsigned char *AllocWithFlags(unsigned int size, int flags);
void ReleaseImageBuffer(CanvasSurface *surface);

/* Gives the surface a new pixel buffer of widthTiles x heightTiles tiles in
 * its current format (the old buffer is released first) and sets the clip
 * rectangle to the whole surface. */
void InitCanvasSurface(CanvasSurface *surface, int widthTiles, unsigned int heightTiles)
{
  int tileBytes;
  unsigned int size;
  ReleaseImageBuffer(surface);
  surface->widthTiles = widthTiles;
  surface->heightTiles = heightTiles;
  if (surface->format == CANVAS_4BPP)
  {
    tileBytes = CANVAS_TILE_BYTES_4BPP;
  }
  else
  {
    tileBytes = CANVAS_TILE_BYTES_8BPP;
  }
  size = surface->widthTiles * surface->heightTiles;
  size = size * tileBytes;
  surface->size = size;
  surface->pixels = AllocWithFlags(size, 0);
  surface->clipLeft = 0;
  surface->clipTop = 0;
  surface->clipRight = surface->widthTiles * CANVAS_TILE;
  surface->clipBottom = surface->heightTiles * CANVAS_TILE;
}
