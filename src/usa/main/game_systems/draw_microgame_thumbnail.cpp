#include "wwdiy/microgame_engine.h"

#define PREVIEW_WIDTH 192
#define PREVIEW_HEIGHT 128
#define PREVIEW_WIDTH_TILES 24
#define GAME_BACKGROUND 0x100
#define ART_ORIGIN 256 /* added to a place so that it stays positive */
#define PIXEL_EMPTY_BACKGROUND 14
#define PIXEL_BORDER 1

extern "C" {
void FillCanvas(CanvasSurface *, int value);
void SetCanvasPixel(CanvasSurface *, int x, int y, int color);
int GetTiledPixel4bpp(const u8 *, int x, int y, int widthTiles);
int CountActiveMicrogameObjects(u8 *game);
int GetObjectInOrder(u8 *game, int order);
int GetObjectSize(u8 *game, int object);
u8 *GetObjectFrameTiles_020314c0(u8 *game, int object, int art, int frame);
}

#pragma always_inline on
static inline u8 *GetGame(MicrogameRuntime *runtime) {
    return runtime->game;
}

/* Draws the start of a game (`runtime` holds it with its rules decoded) into
 * the middle of a canvas, every scale-th pixel: the background, with empty
 * pixels in colour 14, then, with `drawObjects`, the objects from back to
 * front and, with `drawBorder`, a line around it. */
extern "C" void DrawMicrogameThumbnail(MicrogameRuntime *runtime, CanvasSurface *canvas,
                                       bool drawObjects, bool drawBorder, int scale) {
    u8 *game = GetGame(runtime);
    FillCanvas(canvas, 0);
    int width = PREVIEW_WIDTH / scale;
    int height = PREVIEW_HEIGHT / scale;
    unsigned left = (canvas->widthTiles * 8 - width) / 2;
    unsigned top = ((int)canvas->heightTiles * 8 - height) / 2;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int pixel = GetTiledPixel4bpp(game + GAME_BACKGROUND, x * scale, y * scale,
                                          PREVIEW_WIDTH_TILES);
            if (pixel == 0)
                pixel = PIXEL_EMPTY_BACKGROUND;
            SetCanvasPixel(canvas, left + x, top + y, pixel);
        }
    }
    if (drawObjects) {
        for (int i = CountActiveMicrogameObjects(game) - 1; i >= 0; i--) {
            int object = GetObjectInOrder(game, i);
            int size = MICROGAME_ART_SIZE(GetObjectSize(game, object));
            MicrogameObject *live = &runtime->objects[object];
            u8 *tiles = GetObjectFrameTiles_020314c0(game, object, live->art, 0);
            int columns = size / scale, rows = size / scale;
            int artX = live->x / 4096 - size / 2;
            int artY = live->y / 4096 - size / 2;
            int origin = ART_ORIGIN;
            origin /= scale;
            int restX = artX % scale;
            int restY = artY % scale;
            short startX = (artX + (scale + ART_ORIGIN - 1)) / scale - origin;
            short startY = (artY + (scale + ART_ORIGIN - 1)) / scale - origin;
            for (int row = 0; row < rows; row++) {
                for (int column = 0; column < columns; column++) {
                    int pixel = GetTiledPixel4bpp(tiles, column * scale + restX,
                                                  row * scale + restY, size / 8);
                    if (pixel) {
                        int x = column + startX;
                        int y = row + startY;
                        if (x >= 0 && y >= 0 && x < width && y < height)
                            SetCanvasPixel(canvas, left + startX + column, top + startY + row,
                                           pixel);
                    }
                }
            }
        }
    }
    if (drawBorder) {
        for (int x = -1; x < width + 1; x++) {
            SetCanvasPixel(canvas, left + x, top - 1, PIXEL_BORDER);
            SetCanvasPixel(canvas, left + x, top + height, PIXEL_BORDER);
        }
        for (int y = -1; y < height + 1; y++) {
            SetCanvasPixel(canvas, left - 1, top + y, PIXEL_BORDER);
            SetCanvasPixel(canvas, left + width, top + y, PIXEL_BORDER);
        }
    }
}
