/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderObjectThumbnail ov012_021e75e4_usa_RenderObjectThumbnail
#define GetTiledPixel4bpp target_0202ccb8
#define SetCanvasPixel target_01ff89bc
#define IsObjectSlotUsed target_02030964
#define GetObjectSize target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define FillCanvas target_01ff8398
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
int IsObjectSlotUsed(u8 *game, int object), GetObjectSize(u8 *game, int object),
    GetTiledPixel4bpp(u8 *tiles, int x, int y, int widthTiles);
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int animation, int frame);
void FillCanvas(u8 *canvas, int color), SetCanvasPixel(u8 *canvas, int x, int y, int color);
}

/* The thumbnail is 32 x 32 pixels. */
#define THUMBNAIL_SIZE 32

/* Draws the first frame of an animation of an object of `game` into the
 * 32 x 32 canvas `image` (the animation chooser of an import): object
 * size 0 (16 x 16) and 1 (32 x 32) are copied centred, size 2 (48 x 48)
 * keeps two of every three pixels and size 3 (64 x 64) every other pixel.
 * Nothing is drawn for an unused object or a missing frame. */
extern "C" void RenderObjectThumbnail(MicrogameMaker *, u8 *game, u8 *image, int object,
                                      int animation) {
  if (!IsObjectSlotUsed(game, object) || !image)
    return;
  u8 *pixels = GetObjectFrameTiles_02031498(game, object, animation, 0);
  if (!pixels)
    return;
  FillCanvas(image, 0);
  int size = GetObjectSize(game, object);
  int tiles = (size + 1) * 2; /* the frame's width in 8-pixel tiles */
  switch (size) {
  case 0: {
    int offset = (THUMBNAIL_SIZE - tiles * 8) / 2;
    for (int y = 0; y < 16; y++)
      for (int x = 0; x < 16; x++) {
        SetCanvasPixel(image, x + offset, y + offset,
                        GetTiledPixel4bpp(pixels, x, y, tiles));
      }
    break;
  }
  case 1: {
    int offset = (THUMBNAIL_SIZE - tiles * 8) / 2;
    for (int y = 0; y < 32; y++)
      for (int x = 0; x < 32; x++) {
        SetCanvasPixel(image, x + offset, y + offset,
                        GetTiledPixel4bpp(pixels, x, y, tiles));
      }
    break;
  }
  case 2:
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 0, y * 3 + 0, tiles);
          SetCanvasPixel(image, x * 2 + 0, y * 2 + 0, pixel);
        }
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 1, y * 3 + 0, tiles);
          SetCanvasPixel(image, x * 2 + 1, y * 2 + 0, pixel);
        }
      }
      for (int x = 0; x < 16; x++) {
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 0, y * 3 + 1, tiles);
          SetCanvasPixel(image, x * 2 + 0, y * 2 + 1, pixel);
        }
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 1, y * 3 + 1, tiles);
          SetCanvasPixel(image, x * 2 + 1, y * 2 + 1, pixel);
        }
      }
    }
    break;
  case 3: {
    /* Unsigned counters in do-while loops: two for loops over ints compile
     * differently. */
    unsigned x, y;
    y = 0;
    do {
      x = 0;
      do {
        int pixel = GetTiledPixel4bpp(pixels, x * 2, y * 2, tiles);
        SetCanvasPixel(image, x, y, pixel);
        x++;
      } while ((int)x < 32);
      y++;
    } while ((int)y < 32);
    break;
  }
  }
}
