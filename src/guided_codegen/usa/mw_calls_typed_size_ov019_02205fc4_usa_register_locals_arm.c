/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRegionPreviewIcon ov019_02205fc4_usa_register_locals
#define SetCanvasPixel target_01ff89bc
#define ClampInt_021e93b8 target_021e93b8
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef unsigned char u8;
#include "wwdiy/canvas.h"

void SetCanvasPixel(CanvasSurface *, int x, int y, u8 colour);
void ClampInt_021e93b8(int *, int min, int max);

/* The icon: a 20 x 14 pixel frame with the area inside it. */
#define ICON_WIDTH 20
#define ICON_HEIGHT 14
#define FRAME_COLOUR 4
#define AREA_COLOUR 7

/* Draws a small map of an area on `surface` at (originX, originY): a
 * 20 x 14 frame in colour 4 and the outline of the area (left, top) -
 * (right, bottom) in colour 7, scaled as in DrawPositionPreviewIcon (x x
 * 20 / 192, y x 14 / 128) and kept inside the frame. `editor` is not
 * used. */
void DrawRegionPreviewIcon(int editor, int left, int top,
                                        int right, int bottom, int surface,
                                        int originX, int originY)

{
  register int i;
  int insetLeft;
  int insetTop;
  int insetRight;
  int insetBottom;

  i = 0;
  do {
    SetCanvasPixel((CanvasSurface *)surface, originX + i, originY, FRAME_COLOUR);
    SetCanvasPixel((CanvasSurface *)surface, originX + i, originY + (ICON_HEIGHT - 1), FRAME_COLOUR);
    i = i + 1;
  } while (i < ICON_WIDTH);
  i = 1;
  do {
    SetCanvasPixel((CanvasSurface *)surface, originX, originY + i, FRAME_COLOUR);
    SetCanvasPixel((CanvasSurface *)surface, originX + (ICON_WIDTH - 1), originY + i, FRAME_COLOUR);
    i = i + 1;
  } while (i < ICON_HEIGHT - 1);
  insetLeft = left * ICON_WIDTH / 192;
  insetTop = top * ICON_HEIGHT / 128;
  insetRight = right * ICON_WIDTH / 192;
  insetBottom = bottom * ICON_HEIGHT / 128;
  ClampInt_021e93b8(&insetLeft, 1, ICON_WIDTH - 2);
  ClampInt_021e93b8(&insetTop, 1, ICON_HEIGHT - 2);
  ClampInt_021e93b8(&insetRight, 1, ICON_WIDTH - 2);
  ClampInt_021e93b8(&insetBottom, 1, ICON_HEIGHT - 2);
  for (i = insetLeft; i <= insetRight; i = i + 1) {
    SetCanvasPixel((CanvasSurface *)surface, originX + i, originY + insetTop, AREA_COLOUR);
    SetCanvasPixel((CanvasSurface *)surface, originX + i, originY + insetBottom,
                    AREA_COLOUR);
  }
  for (i = insetTop; i <= insetBottom; i = i + 1) {
    SetCanvasPixel((CanvasSurface *)surface, originX + insetLeft, originY + i, AREA_COLOUR);
    SetCanvasPixel((CanvasSurface *)surface, originX + insetRight, originY + i, AREA_COLOUR);
  }
  return;
}
