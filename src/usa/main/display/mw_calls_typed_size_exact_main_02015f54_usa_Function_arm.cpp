/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCanvasScatterBand main_02015f54_usa_Function
#define Get8bppTiledPixelAddress target_02012d9c
#define MIi_CpuCopyFast target_020955c4
#define MIi_CpuClearFast target_02095568
/* NAMES END */
#include "wwdiy/canvas.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" u8 *Get8bppTiledPixelAddress(void *pixels, int x, int y, int widthTiles);
extern "C" void MIi_CpuCopyFast(void *source, void *destination, int size);
extern "C" void MIi_CpuClearFast(u32 value, void *destination, int size);

/* 20.12 fixed-point multiply, rounded. */
static inline int FX_MUL(int a, int b) {
  return (int)(((long long)a * b + 0x800) >> 12);
}

/* An entry of InitCanvasDisplacementField's table (buffers[0]): how far
 * the pixel at that distance from the centre moves, per unit of r2. */
struct CanvasOffset16 {
  short x, y;
};

/* Bytes from one 8-pixel tile row to the next in an 8-bit tile. */
#define TILE_ROW_BYTES 8
/* Frames after which the effect ends. */
#define SCATTER_FRAMES 60

/* Draws the next band of rows (rowStart to rowEnd) of the canvas clear
 * effect that InitCanvasDisplacementField sets up (run by
 * FreeCanvasToolBuffer 0x02015e9c, graphics editor tool step
 * ApplyCanvasToolStep_FreeBuffer). Only the top-left quarter is walked;
 * each pixel and its three mirror images in the other quarters (the
 * pointers p1-p3 walk the mirrored pixels in the copy in buffers[2]) move
 * away from the centre by the table entry for their distance times
 * (frame * 3 / 4)^2 + the squared distance, and are written into
 * buffers[3] where they stay inside the clip rectangle. After the band
 * that reaches the centre row the frame is complete: buffers[3] is copied
 * to the pixels and refilled with fillColor, and `frame` advances. Returns
 * nonzero after frame 60: the pixels have probably flown off the canvas.
 * Pointer stepping follows the 8-bit tile layout (64 bytes a tile, 8 a
 * row; 0x38 and 0x39 cross to the next tile). */
extern "C" int DrawCanvasScatterBand(CanvasBitmap *canvas) {
  CanvasEffectState *effect = &canvas->tool.effect;
  u8 done;
  int halfWidth;
  int widthTiles;
  widthTiles = canvas->surface.widthTiles;
  halfWidth = effect->width >> 1;
  done = 0;
  u8 *p0 = Get8bppTiledPixelAddress(canvas->buffers[2], canvas->surface.clipLeft,
                                effect->rowStart, widthTiles);
  u8 *p3 = Get8bppTiledPixelAddress(canvas->buffers[2], canvas->surface.clipRight - 1,
                                (canvas->surface.clipBottom - 1) -
                                    (effect->rowStart - canvas->surface.clipTop),
                                widthTiles);
  int y = effect->rowStart;
  int dy = y - effect->centerY;
  int mirrorY = (canvas->surface.clipBottom - 1) - (y - canvas->surface.clipTop);
  int time = (effect->frame << 10) * 3;
  while (y < effect->rowEnd) {
    int tableRow = -dy * (halfWidth + 1);
    u8 *p1 = p0 + effect->rowBytes - 0x39;
    u8 *p2 = p3 - (effect->rowBytes - 0x39);
    int mirrorX = canvas->surface.clipRight - 1;
    int dx = canvas->surface.clipLeft - effect->centerX;
    int x = canvas->surface.clipLeft;
    if (x <= effect->centerX) {
      while (x <= effect->centerX) {
        int r2 = FX_MUL(time, time) + ((dx + 1) * (dx + 1) + (dy + 1) * (dy + 1));
        int moveX = FX_MUL(((CanvasOffset16 *)canvas->buffers[0])[tableRow - dx].x, r2);
        int moveY = FX_MUL(((CanvasOffset16 *)canvas->buffers[0])[tableRow - dx].y, r2);
        int toX = x - (moveX >> 12);
        int toY = y - (moveY >> 12);
        if (toX >= canvas->surface.clipLeft && toX < canvas->surface.clipRight &&
            toY >= canvas->surface.clipTop && toY < canvas->surface.clipBottom) {
          int mirrorToX = mirrorX + (moveX >> 12);
          int mirrorToY = mirrorY + (moveY >> 12);
          *Get8bppTiledPixelAddress(canvas->buffers[3], toX, toY, widthTiles) = *p0;
          *Get8bppTiledPixelAddress(canvas->buffers[3], mirrorToX, toY, widthTiles) = *p1;
          *Get8bppTiledPixelAddress(canvas->buffers[3], toX, mirrorToY, widthTiles) = *p2;
          *Get8bppTiledPixelAddress(canvas->buffers[3], mirrorToX, mirrorToY, widthTiles) = *p3;
        }
        p0++;
        p1--;
        p2++;
        p3--;

        if ((x & 7) == 7) {
          p0 += 0x38;
          p1 -= 0x38;
          p2 += 0x38;
          p3 -= 0x38;
        }
        x++;
        mirrorX--;
        dx++;
      }
    }
    int rowBytes = effect->rowBytes;
    int adjust = -(rowBytes / 2 - 1);
    if ((y & 7) == 7)
      adjust += 0x38 - (canvas->surface.clipLeft << 4);
    else
      adjust += rowBytes - TILE_ROW_BYTES;
    y++;
    p0 -= adjust;
    p3 += adjust;
    mirrorY--;
    dy++;
  }
  /* The next band; after the centre row start again at the top. */
  int end = effect->rowEnd;
  if (end >= effect->centerY + 1) {
    done = 1;
    effect->rowStart = canvas->surface.clipTop;
  } else
    effect->rowStart = end;
  int limit = effect->centerY + 1;
  int next = effect->rowStart + effect->rowsPerFrame;
  if (next > limit)
    next = limit;
  effect->rowEnd = next;
  if (done) {
    MIi_CpuCopyFast(canvas->buffers[3], canvas->surface.pixels, canvas->surface.size);
    u32 color = canvas->fillColor;
    MIi_CpuClearFast(color | ((color << 24) | (color << 16) | (color << 8)), canvas->buffers[3],
              canvas->surface.size);
    effect->frame++;
  }
  return (u32)effect->frame > SCATTER_FRAMES;
}
