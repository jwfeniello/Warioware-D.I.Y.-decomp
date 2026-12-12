/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectFrameAreaEmpty main_0202d090_usa_typed_bounded_records
#define DestructImageBuffer target_01ff81fc
#define GetObjectSize target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define DrawScaledObjectFrame target_0202ce24
/* NAMES END */
#include "wwdiy/canvas.h"

typedef unsigned char u8;
int GetObjectSize(u8 *game, int object);
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int art, int frame);
CanvasSurface *DestructImageBuffer(CanvasSurface *canvas);
void ConstructImageBuffer(CanvasSurface *canvas);
void InitCanvasSurface(CanvasSurface *canvas, int widthTiles, int heightTiles);
void DrawScaledObjectFrame(u8 *game, CanvasSurface *canvas, int object, int art, int frame,
                           int left, int top, int width, int height, int scale);

/* Returns 1 when the `width` x `height` area at (left, top) of frame `frame`
 * of art `art` of object `object` is fully transparent: it is copied at
 * scale 1 into a temporary 4-bit canvas, which is then checked for a
 * nonzero byte. Returns 0 when the object has no such frame. */
int IsObjectFrameAreaEmpty(u8 *game, int object, int art, int frame, int left, int top,
                                 int width, int height)
{
  unsigned char *pixels;
  unsigned int i;
  int value;
  CanvasSurface canvas;

  GetObjectSize(game, object);  /* result not used */
  if (GetObjectFrameTiles_02031498(game, object, art, frame) == 0)
    return 0;
  ConstructImageBuffer(&canvas);
  InitCanvasSurface(&canvas, width / CANVAS_TILE, height / CANVAS_TILE);
  DrawScaledObjectFrame(game, &canvas, object, art, frame, left, top, width, height, 1);
  pixels = canvas.pixels;
  for (i = 0; i < canvas.size; ++i) {
    value = *pixels++;
    if (value != 0) {
      DestructImageBuffer(&canvas);
      return 0;
    }
  }
  DestructImageBuffer(&canvas);
  return 1;
}
