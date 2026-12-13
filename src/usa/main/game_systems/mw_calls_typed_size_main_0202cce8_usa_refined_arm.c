/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectArtIcon main_0202cce8_usa_refined
#define SetCanvasPixel target_01ff89bc
#define IsObjectSlotUsed target_02030964
#define GetObjectSize target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define GetTiledPixel4bpp target_0202ccb8
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void SetCanvasPixel(CanvasSurface *canvas, int x, int y, unsigned char color);
int IsObjectSlotUsed(u8 *game, int object);
int GetObjectSize(u8 *game, int object);           /* art size n */
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int art, int frame);
/* Pixel (x, y) of 4-bit tiles laid out `widthTiles` tiles to a row. */
u8 GetTiledPixel4bpp(u8 *tiles, int x, int y, int widthTiles);

#define ICON_SIZE 16          /* the icon is 16 x 16 pixels */
#define ICON_LEFT 8           /* drawn at (8, 8), framed one pixel outside */
#define ICON_BACKGROUND 0xE   /* colour for transparent pixels */
#define ICON_FRAME 1          /* colour of the frame */

/* Draws a 16 x 16 icon of frame 0 of art `art` of object `object` at (8, 8)
 * on `canvas`, taking every (n + 1)th pixel of the (n + 1) * 16 pixel art, with
 * transparent pixels in colour 0xE, and a frame of colour 1 around it. */
void DrawObjectArtIcon(u8 *game, CanvasSurface *canvas, int object, int art) {
    int step;
    u8 *tiles;
    int widthTiles;
    int y;
    int x;
    int i;
    int j;
    u8 color;

    if (IsObjectSlotUsed(game, object) == 0) {
        return;
    }
    tiles = GetObjectFrameTiles_02031498(game, object, art, 0);
    if (tiles == 0) {
        return;
    }
    step = GetObjectSize(game, object) + 1;
    widthTiles = step * 2;   /* MICROGAME_ART_SIZE(n) / 8 */
    for (y = 0; y < ICON_SIZE; y++) {
        for (x = 0; x < ICON_SIZE; x++) {
            color = GetTiledPixel4bpp(tiles, x * step, y * step, widthTiles);
            if (color == 0) {
                color = ICON_BACKGROUND;
            }
            SetCanvasPixel(canvas, x + ICON_LEFT, y + ICON_LEFT, color);
        }
    }
    for (i = -1; i < ICON_SIZE + 1; i++) {
        SetCanvasPixel(canvas, i + ICON_LEFT, ICON_LEFT - 1, ICON_FRAME);
        SetCanvasPixel(canvas, i + ICON_LEFT, ICON_LEFT + ICON_SIZE, ICON_FRAME);
    }
    for (j = -1; j < ICON_SIZE + 1; j++) {
        SetCanvasPixel(canvas, ICON_LEFT - 1, j + ICON_LEFT, ICON_FRAME);
        SetCanvasPixel(canvas, ICON_LEFT + ICON_SIZE, j + ICON_LEFT, ICON_FRAME);
    }
}
