#include "wwdiy/canvas.h"
typedef unsigned char u8;

/* also for FillPoint's assignment, which must be copied in place */
#pragma always_inline on

struct FillPoint {
  short x, y;
};

extern "C" {
u8 *GetCanvasPixelAddress(CanvasSurface *, int x, int y);
void FreeHeapLocked(void *);
}

/* The fill's use of CanvasBitmap.buffers (InitCanvasFloodFill): the points
 * this step works on, those for the next step, both ended by (-1, -1), and
 * a byte per pixel (row by row, eight columns a tile) that is 1 once the
 * fill has looked at it. */
#define POINTS ((FillPoint *)canvas->buffers[0])
#define NEXT_POINTS ((FillPoint *)canvas->buffers[1])
#define SEEN(x, y) \
  ((u8 (*)[CANVAS_TILE])((u8 *)canvas->buffers[2] + (x)))[(y) * canvas->surface.widthTiles][0]
#define MAX_POINTS 0x4000

#define IS_END(point) ((point).x == -1 && (point).y == -1)
#define FREE_BUFFER(buffer)   \
  if (buffer) {               \
    FreeHeapLocked(buffer);   \
    buffer = 0;               \
  }

/* One frame of the graphics editor's fill tool: the fill spreads from the
 * points of the last frame to the neighbours that have the colour clicked on
 * (replacedColor), painting fillColor or the brush's pattern (whose 0 pixels
 * stay as they are, but let the fill through). With `unknown7C` the points
 * above and below are added to this frame's list, so that it runs up and down
 * as far as it can, and those to the sides to the next frame's; without it
 * the other way round. Returns 1 when nothing is left, after freeing the
 * buffers. */
extern "C" int FloodFillStep(CanvasBitmap *canvas) {
  if (!canvas->buffers[2])
    return 1;
  if (!canvas->buffers[0])
    return 1;
  if (!canvas->buffers[1])
    return 1;

  int count;
  for (count = 0; count < MAX_POINTS; count++) {
    POINTS[count] = NEXT_POINTS[count];
    if (IS_END(NEXT_POINTS[count]))
      break;
  }
  NEXT_POINTS[0].x = -1;
  NEXT_POINTS[0].y = -1;

  int i = 0;
  int next = 0;
  for (; i < count; i++) {
    int x = POINTS[i].x;
    int y = POINTS[i].y;
    if (x == -1 && y == -1)
      break;
    if (x < canvas->surface.clipLeft || x >= canvas->surface.clipRight ||
        y < canvas->surface.clipTop || y >= canvas->surface.clipBottom)
      continue;

    u8 *pixel = GetCanvasPixelAddress(&canvas->surface, x, y);
    bool painted = false;
    int color = canvas->fillColor;
    bool plain = true;
    if (canvas->brush->pattern) {
      plain = false;
      /* pattern[row * width + column], in the order the retail code adds;
       * both divisions are unsigned as in DrawPatternPixel. */
      color = (canvas->brush->pattern +
               (x + canvas->surface.clipLeft) % (unsigned)canvas->brush->width)
          [canvas->brush->width *
           ((y + (unsigned)canvas->surface.clipTop) % canvas->brush->height)];
    }
    if (SEEN(x, y))
      continue;
    SEEN(x, y) = 1;

    if (canvas->surface.format == CANVAS_4BPP) {
      if (x & 1) {
        u8 old = *pixel;
        if (canvas->replacedColor == old >> 4) {
          if (plain || color)
            *pixel = (old & 0xf) + (color << 4);
          painted = true;
        }
      } else {
        u8 old = *pixel;
        if ((old & 0xf) == canvas->replacedColor) {
          if (plain || color)
            *pixel = (old & 0xf0) + color;
          painted = true;
        }
      }
    } else {
      if (*pixel == canvas->replacedColor) {
        if (plain || color)
          *pixel = color;
        painted = true;
      }
    }

    if (painted) {
      if (canvas->unknown7C) {
        NEXT_POINTS[next].x = x + 1;
        NEXT_POINTS[next++].y = y;
        NEXT_POINTS[next].x = x - 1;
        NEXT_POINTS[next++].y = y;
        POINTS[count].x = x;
        POINTS[count++].y = y + 1;
        POINTS[count].x = x;
        POINTS[count++].y = y - 1;
      } else {
        POINTS[count].x = x + 1;
        POINTS[count++].y = y;
        POINTS[count].x = x - 1;
        POINTS[count++].y = y;
        NEXT_POINTS[next].x = x;
        NEXT_POINTS[next++].y = y + 1;
        NEXT_POINTS[next].x = x;
        NEXT_POINTS[next++].y = y - 1;
      }
      NEXT_POINTS[next].x = -1;
      NEXT_POINTS[next].y = -1;
    }
  }

  if (IS_END(NEXT_POINTS[0])) {
    FREE_BUFFER(canvas->buffers[2])
    FREE_BUFFER(canvas->buffers[3])
    FREE_BUFFER(canvas->buffers[0])
    FREE_BUFFER(canvas->buffers[1])
    return 1;
  }
  return 0;
}
