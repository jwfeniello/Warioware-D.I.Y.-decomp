/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPositionPreviewIcon ov019_02205e54_usa_lines
#define SetCanvasPixel target_01ff89bc
#define ClampInt_021e93b8 target_021e93b8
#define _s32_div_f target_020b3f68
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/canvas.h"

s32 _s32_div_f(s32, s32);
void SetCanvasPixel(CanvasSurface *, s32 x, s32 y, u8 colour);
void ClampInt_021e93b8(s32 *, s32 min, s32 max);

/* The icon: a 20 x 14 pixel frame with the point inside it. */
#define ICON_WIDTH 20
#define ICON_HEIGHT 14
#define FRAME_COLOUR 4
#define POINT_COLOUR 7

/* Draws a small map of a position on `surface` at (originX, originY): a
 * 20 x 14 frame in colour 4 and a 2 x 2 point in colour 7 at
 * (x x 20 / 192, y x 14 / 128), kept inside the frame. `editor` is not
 * used. */
void DrawPositionPreviewIcon(s32 editor, s32 x, s32 y, s32 surface, s32 originX, s32 originY) {
    s32 pointX;
    s32 pointY;
    s32 i;
    s32 j;

    i = 0;
    do {
        SetCanvasPixel((CanvasSurface *) surface, originX + i, originY, FRAME_COLOUR);
        SetCanvasPixel((CanvasSurface *) surface, originX + i, originY + (ICON_HEIGHT - 1), FRAME_COLOUR);
        i += 1;
    } while (i < ICON_WIDTH);
    j = 1;
    do {
        SetCanvasPixel((CanvasSurface *) surface, originX, originY + j, FRAME_COLOUR);
        SetCanvasPixel((CanvasSurface *) surface, originX + (ICON_WIDTH - 1), originY + j, FRAME_COLOUR);
        j += 1;
    } while (j < ICON_HEIGHT - 1);
    pointX = _s32_div_f(x * ICON_WIDTH, 0xC0);
    pointY = y * ICON_HEIGHT / 128;
    ClampInt_021e93b8(&pointX, 1, ICON_WIDTH - 2);
    ClampInt_021e93b8(&pointY, 1, ICON_HEIGHT - 2);
    SetCanvasPixel((CanvasSurface *) surface, (originX + pointX) - 1, (originY + pointY) - 1, POINT_COLOUR);
    SetCanvasPixel((CanvasSurface *) surface, originX + pointX, (originY + pointY) - 1, POINT_COLOUR);
    SetCanvasPixel((CanvasSurface *) surface, (originX + pointX) - 1, originY + pointY, POINT_COLOUR);
    SetCanvasPixel((CanvasSurface *) surface, originX + pointX, originY + pointY, POINT_COLOUR);
}
