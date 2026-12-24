#include "wwdiy/canvas.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef long long s64;

extern "C" {
u8 *Get8bppTiledPixelAddress(void *pixels, int x, int y, int widthTiles);
extern const short FX_SinCosTable_[];
}

#pragma always_inline on

#define FX_ONE 0x1000
/* one row of the table of distances, buffers[0]: columns 0 to 96 right of
 * the centre */
#define TABLE_COLUMNS 97
/* from the last column of a tile to the first of the next, 8 bits a pixel */
#define NEXT_TILE (CANVAS_TILE_BYTES_8BPP - CANVAS_TILE)

/* The product of two 20.12 numbers, rounded. */
static inline int Multiply(int a, int b) {
  return (int)(((s64)a * b + 0x800) >> 12);
}

/* 65536 / (2 pi) in 32.32: radians (20.12) to a 16-bit angle. */
static inline u16 ToAngle(int radians) {
  return (u16)(((s64)radians * 0x28BE60DB9391LL + 0x80000000000LL) >> 44);
}

static inline short Sine(int angle) { return FX_SinCosTable_[(angle >> 4) * 2]; }
static inline short Cosine(int angle) { return FX_SinCosTable_[(angle >> 4) * 2 + 1]; }

/* The spinning canvas clear of the graphics editor (StepCanvasSpinEffect):
 * draws this frame's band of rows of the turned picture from buffers[2], the
 * copy of the canvas, into buffers[3]. Only the upper left quarter is worked
 * out, up to the centre: the pixel at the same place in the other three
 * quarters is a turn by 90 degrees or a half turn away. The angle falls with
 * the distance from the centre, and what comes from outside the picture is
 * blank. Returns 1 when the band was the last, and moves on to the next. */
extern "C" int DrawCanvasSpinEffectBand(CanvasBitmap *canvas, int angle, int scale) {
  int done = 0;
  u8 blank = canvas->fillColor;
  int halfWidth = canvas->tool.effect.width >> 1;
  int halfHeight = canvas->tool.effect.height >> 1;
  int widthTiles = canvas->surface.widthTiles;
  int *distances = (int *)canvas->buffers[0];

  u8 *upperLeft = Get8bppTiledPixelAddress(canvas->buffers[3], canvas->surface.clipLeft,
                                           canvas->tool.effect.rowStart, widthTiles);
  u8 *lowerRight = Get8bppTiledPixelAddress(
      canvas->buffers[3], canvas->surface.clipRight - 1,
      canvas->surface.clipBottom - 1 - (canvas->tool.effect.rowStart - canvas->surface.clipTop),
      widthTiles);

  int tableRow;
  int row = canvas->tool.effect.rowStart;
  int above = row - canvas->tool.effect.centerY - 1;
  int y = above * scale;
  tableRow = -above * TABLE_COLUMNS;
  for (; row < canvas->tool.effect.rowEnd; row++) {
    u8 *upperRight = upperLeft + canvas->tool.effect.rowBytes - (NEXT_TILE + 1);
    u8 *lowerLeft = lowerRight - (canvas->tool.effect.rowBytes - (NEXT_TILE + 1));
    int column = canvas->surface.clipLeft;
    int fromCenter = column - canvas->tool.effect.centerX;
    int x = (fromCenter - 1) * scale;
    y += scale;
    tableRow -= TABLE_COLUMNS;

    for (; column <= canvas->tool.effect.centerX; column++, fromCenter++) {
      x += scale;
      int nearness = FX_ONE - (distances[tableRow - fromCenter] >> canvas->tool.effect.widthShift);
      int turn = ToAngle(Multiply(angle, Multiply(nearness, nearness)));
      int cosine = Cosine(turn);
      int sine = Sine(turn);
      int xCosine = Multiply(cosine, x);
      int xSine = Multiply(sine, x);
      int ySine = Multiply(sine, y);
      int yCosine = Multiply(cosine, y);

      /* where the pixels of the left half (1) and of the right half (2) come
       * from, relative to the centre; x1 is still in 20.12 */
      int x2, y2, x1, y1;
      x1 = xCosine - ySine;
      x2 = -(xCosine + ySine) >> 12;
      int down1 = xSine + yCosine;
      int down2 = yCosine - xSine;
      y1 = down1 >> 12;
      y2 = down2 >> 12;

      if ((x1 >> 12) < -halfWidth || (x1 >> 12) >= halfWidth || y1 < -halfHeight ||
          y1 >= halfHeight) {
        *upperLeft = blank;
        *lowerRight = blank;
      } else {
        *upperLeft = *Get8bppTiledPixelAddress(canvas->buffers[2],
                                               canvas->tool.effect.centerX + (x1 >> 12),
                                               canvas->tool.effect.centerY + y1, widthTiles);
        *lowerRight = *Get8bppTiledPixelAddress(canvas->buffers[2],
                                                canvas->tool.effect.centerX - 1 - (x1 >> 12),
                                                canvas->tool.effect.centerY - 1 - y1, widthTiles);
      }
      if (x2 < -halfWidth || x2 >= halfWidth || y2 < -halfHeight || y2 >= halfHeight) {
        *upperRight = blank;
        *lowerLeft = blank;
      } else {
        *upperRight = *Get8bppTiledPixelAddress(canvas->buffers[2],
                                                canvas->tool.effect.centerX + x2,
                                                canvas->tool.effect.centerY + y2, widthTiles);
        *lowerLeft = *Get8bppTiledPixelAddress(canvas->buffers[2],
                                               canvas->tool.effect.centerX - 1 - x2,
                                               canvas->tool.effect.centerY - 1 - y2, widthTiles);
      }

      upperLeft++;
      upperRight--;
      lowerLeft++;
      lowerRight--;
      if ((column & 7) == 7) {
        upperLeft += NEXT_TILE;
        upperRight -= NEXT_TILE;
        lowerLeft += NEXT_TILE;
        lowerRight -= NEXT_TILE;
      }
    }

    /* back to the first column, one row further */
    int back = -(canvas->tool.effect.rowBytes / 2 - 1);
    if ((row & 7) == 7)
      back += NEXT_TILE - canvas->surface.clipLeft * 16;
    else
      back += canvas->tool.effect.rowBytes - CANVAS_TILE;
    upperLeft -= back;
    lowerRight += back;
  }

  if (canvas->tool.effect.rowStart <= canvas->surface.clipTop) {
    done = 1;
    canvas->tool.effect.rowEnd = canvas->tool.effect.centerY + 1;
  } else {
    canvas->tool.effect.rowEnd = canvas->tool.effect.rowStart;
  }
  int start = canvas->surface.clipTop;
  int next = canvas->tool.effect.rowEnd - canvas->tool.effect.rowsPerFrame;
  if (start < next)
    start = next;
  canvas->tool.effect.rowStart = start;
  return done;
}
